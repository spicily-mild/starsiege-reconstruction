#!/usr/bin/env python3
"""RTPatch (.rtp) parser / applier, stdlib only.

A Python port of rtptool (Rust), https://github.com/bwrsandman/rtptool : parser.rs, reader.rs, codec.rs,
apply.rs, lib.rs and bin/rtpatch.rs, ported faithfully (same field gating, same adaptive-Huffman tree
arithmetic on a flat byte buffer, same opcode interpreter). Additions over rtptool, marked "(ext)":
  * accepts a Pocket Soft self-extracting patch exe and locates the embedded "K*" payload;
  * keeps per-record byte ranges and the raw fields rtptool skips (seek, disk index, attrs, metadata,
    entry names), and reports bytes after the EOF record (`records`, `hexdump`);
  * checks the result against the destination entry's w2 checksum and size;
  * `extract` also writes the decompressed opcode stream (.ops), `ops` disassembles it;
  * the RTPatch 5.00 container of the Starsiege patches (version word 0x01f4; rtptool targets 0x0209):
    an installer-command block after the header (cmd_flags bit 4), and record nibble 2, which rtptool
    calls RENAME but which here carries a whole new file compressed with the diff codec (no opcode
    stream; the decompressed bytes are the file, and match the entry's w1/w2). It is listed as ADD and
    written out by `extract` and `apply`. The record VLIs rtptool calls seek/checksum are, in these
    patches, indexes into the directory table (source dir, dest dir). The u32 rtptool skips as `_unk4`
    (shown as unk4) equals the decompressed length (opcode stream for MODIFY, file for ADD) in every
    record checked. The self-extractor ends with u32 payload offset + "DKNJ"; the 10-byte record
    metadata was all zero in these patches.

usage: python3 -I scripts/rtpatch.py inspect PATCH [-v]
       python3 -I scripts/rtpatch.py list PATCH [-t modify|add|new|delete|mkdir|all]
       python3 -I scripts/rtpatch.py records PATCH            every record: offsets, raw fields, entries, gaps
       python3 -I scripts/rtpatch.py hexdump PATCH OFF [LEN]   bytes at a payload-relative offset
       python3 -I scripts/rtpatch.py extract PATCH [--out DIR] [--file NAME] [--new-only]   ADD files -> DIR/files/
       python3 -I scripts/rtpatch.py ops PATCH --file NAME [--max N]   disassemble the opcode stream
       python3 -I scripts/rtpatch.py apply PATCH --source DIR --output DIR [--file NAME] [--out-file PATH]
                                         [--no-checksum]   MODIFY results and ADD files
PATCH is a .rtp file or a self-extracting patch exe (never executed; only read). --file is a
case-insensitive substring match on the record filename, as in rtptool. Payload offsets printed are
relative to the start of the "K*" payload; `inspect` prints where that payload sits in the file.

The format notes are rtptool's SPEC.md (RTPatch 2.09 / PATCH 6.01, reverse-engineered there).

rtptool licence (MIT), kept as required:
  MIT License
  Copyright (c) 2026 Sandy Carter
  Permission is hereby granted, free of charge, to any person obtaining a copy of this software and
  associated documentation files (the "Software"), to deal in the Software without restriction,
  including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense,
  and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so,
  subject to the following conditions:
  The above copyright notice and this permission notice shall be included in all copies or substantial
  portions of the Software.
  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT
  LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN
  NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,
  WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
  SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
"""
import hashlib, os, struct, sys


class RtpError(Exception):
    pass


class ChecksumMismatch(RtpError):
    def __init__(self, filename, expected, actual):
        super().__init__("checksum mismatch for '%s': patch expects 0x%08x, source computed 0x%08x"
                         " -- wrong source version?" % (filename, expected, actual))
        self.filename, self.expected, self.actual = filename, expected, actual


# ---------------------------------------------------------------- reader.rs
class Reader:
    def __init__(self, data, pos=0):
        self.data, self.pos = data, pos

    def read_exact(self, n):
        if self.pos + n > len(self.data):
            raise RtpError('unexpected end of data at offset 0x%08x: need %d bytes, %d available'
                           % (self.pos, n, len(self.data) - self.pos))
        s = self.data[self.pos:self.pos + n]
        self.pos += n
        return s

    def u8(self):
        return self.read_exact(1)[0]

    def u16_le(self):
        return struct.unpack('<H', self.read_exact(2))[0]

    def u32_le(self):
        return struct.unpack('<I', self.read_exact(4))[0]

    def lp_string(self):
        n = self.u8()
        if n == 0xFF:
            n = self.u16_le()
        if n == 0:
            return ''
        raw = self.read_exact(n)
        if raw[-1:] == b'\0':
            raw = raw[:-1]
        return raw.decode('latin-1')

    def vli(self):
        return vli_read(self.u8)


def vli_read(next_byte):
    """SPEC §5: lead byte, bit7 = sign, run of 1-bits from bit 6 = number of LE continuation bytes."""
    b = next_byte()
    sign = b & 0x80
    count, mask = 0, 0x40
    while mask and (b & mask):
        count += 1
        mask >>= 1
    if count == 0:
        val = b & 0x3F
    else:
        high = b & ((0x40 >> count) - 1)
        tail = 0
        for i in range(count):
            tail |= next_byte() << (8 * i)
        val = (high << (8 * count)) | tail
    return -val if sign else val


# ---------------------------------------------------------------- types.rs
REC_NAMES = {1: 'EOF', 2: 'ADD',  # rtptool: 2 = RENAME; see docstring (ext)
             3: 'NEW', 4: 'MODIFY', 5: 'MKDIR', 6: 'DELETE'}


class Entry:
    __slots__ = ('file_size', 'b0', 'b1', 'w1', 'w2', 'raw24', 'raw10', 'extra', 'alt_path', 'offset')

    def name(self):  # (ext) the 24-byte descriptor starts with the short name in rtptool's description
        return self.raw24[:16].split(b'\0')[0].decode('latin-1')


class Record:
    def __init__(self):
        self.__dict__.update(rec_type=0, rec_flags=0, filename='', src_path=None, dst_path=None,
                             file_mod_flags=0, new_file_size=0, patch_data_offset=0, patch_data_size=0,
                             src_count=0, src_entries=[], dst_entries=[],
                             # (ext) raw fields rtptool reads and drops
                             start=0, end=0, option_flags=0, seek=None, chk=None, disk_idx=None,
                             attrs=None, mkdir=None, metadata=b'', unk4=None)

    @property
    def type_name(self):
        return REC_NAMES.get(self.rec_type, 'UNKNOWN')

    def has_diff(self):
        return self.rec_type == 4 and self.patch_data_size > 0

    def has_file(self):  # (ext) nibble 2 with inline data: a whole compressed file
        return self.rec_type == 2 and self.patch_data_size > 0


class Header:
    pass


# ---------------------------------------------------------------- parser.rs
FLAG_EXT_TYPE_PRESENT = 0x8000
FLAG_DIR_TABLE = 0x0200
CMD_FLAG_COMBINE_ID = 0x0004
CMD_FLAG_SCRIPT = 0x0010  # (ext) inferred, see parse_header
REC_HAS_OPTION_FLAGS = 0x0002
REC_HAS_FILENAME = 0x0004
REC_HAS_DISK_IDX = 0x0080
REC_HAS_ATTRS = 0x0100
REC_HAS_PATHS = 0x0200
OPT_HAS_SEEK = 0x00C0


class RtpPatch:
    pass


def parse(data, base=0):
    """Parse the payload starting at data[base:]. Offsets in records are relative to base (ext)."""
    raw = data[base:]
    r = Reader(raw)
    p = RtpPatch()
    p.base, p.file_size = base, len(data)
    p.header = parse_header(r)
    p.dirs = parse_dir_table(r, p.header)
    p.records = parse_records(r, p.header)
    p.end = r.pos  # (ext) first byte after the EOF record
    p.raw = raw
    return p


def parse_header(r):
    h = Header()
    magic = r.read_exact(2)
    if magic != b'K*':
        raise RtpError('invalid magic: expected 4b 2a, got %s' % magic.hex())
    h.version = r.u16_le()
    if h.version > 0x0209:
        raise RtpError('unsupported version 0x%04x (max 0x0209)' % h.version)
    h.flags = r.u16_le()
    h.ext_type_flags = r.u32_le() if h.flags & FLAG_EXT_TYPE_PRESENT else 0
    h.option_flags = r.u16_le()
    if h.ext_type_flags & 7:
        raise RtpError('unsupported ext_type_flags 0x%08x: low 3 bits must be zero' % h.ext_type_flags)
    h.extra_mode = bool((h.ext_type_flags >> 16) & 1)
    h.patch_total_size = r.u32_le()
    h.reserved_a = r.u32_le()
    h.default_attrs = r.u16_le()
    h.reserved_b = r.u16_le()
    h.cmd_flags = r.u16_le()
    h.combine_mode_id = r.u32_le() if h.cmd_flags & CMD_FLAG_COMBINE_ID else None
    h.reserved_c = r.u32_le()
    h.script = None
    if h.cmd_flags & CMD_FLAG_SCRIPT:
        # (ext) not in rtptool: seen in the RTPatch 5.00 (version 0x01f4) Starsiege patches. A block of
        # installer commands (set variable from registry/INI, write INI, registry), sized by a VLI.
        # Gate bit and the leading byte are inferred from these files only.
        h.script_lead = r.u8()
        h.script_count = r.vli()
        n = r.vli()
        h.script_offset = r.pos
        h.script = r.read_exact(n)
    h.size = r.pos
    return h


def parse_dir_table(r, h):
    if not h.flags & FLAG_DIR_TABLE:
        return []
    return [r.lp_string() for _ in range(r.u16_le())]


def parse_records(r, h):
    records = []
    idx = 0
    while True:
        start = r.pos
        rec_hdr = r.u16_le()
        rtype = (rec_hdr >> 12) & 0xF
        if rtype == 1:
            break
        rec = Record()
        rec.start, rec.rec_type, rec.rec_flags = start, rtype, rec_hdr
        option_flags = h.option_flags
        if rec_hdr & REC_HAS_OPTION_FLAGS:
            option_flags = r.u16_le()
        rec.option_flags = option_flags
        if rec_hdr & REC_HAS_FILENAME:
            rec.filename = r.lp_string()
        if option_flags & OPT_HAS_SEEK:
            rec.seek = r.vli()
            if h.extra_mode:
                rec.chk = r.vli()
        if rec_hdr & REC_HAS_DISK_IDX:
            rec.disk_idx = r.vli()
        if rec_hdr & REC_HAS_ATTRS:
            rec.attrs = r.u16_le()
        if rec_hdr & REC_HAS_PATHS and rtype != 5:
            rec.src_path, rec.dst_path = r.lp_string(), r.lp_string()
        if rtype == 5:
            rec.mkdir = (r.u32_le(), r.u16_le())
        rec.metadata = r.read_exact(10)
        if rtype != 5:
            try:
                parse_record_data(r, rec, h.extra_mode)
            except RtpError as e:
                raise RtpError('record %d: %s' % (idx, e))
        rec.end = r.pos
        records.append(rec)
        idx += 1
    return records


def parse_record_data(r, rec, extra_mode):
    if rec.rec_type == 3:  # NEW
        rec.src_count = r.vli()
        rec.src_entries = [read_entry(r, extra_mode) for _ in range(rec.src_count)]
        rec.new_file_size = next((e.file_size for e in rec.src_entries if e.file_size), 0)
        rec.patch_data_offset, rec.patch_data_size = r.pos, 0
        return
    if rec.rec_type == 4:  # MODIFY
        rec.file_mod_flags = r.u16_le()
        rec.src_count = r.vli()
        dst_count = r.vli()
        rec.unk4 = r.u32_le()
        skip_off = r.u32_le()
        rec.src_entries = [read_entry(r, extra_mode) for _ in range(rec.src_count)]
        rec.dst_entries = [read_entry(r, extra_mode) for _ in range(dst_count)]
    else:  # RENAME, DELETE, others
        dst_count = r.vli()
        rec.unk4 = r.u32_le()
        skip_off = r.u32_le()
        rec.dst_entries = [read_entry(r, extra_mode) for _ in range(dst_count)]
    rec.new_file_size = rec.dst_entries[0].file_size if rec.dst_entries else 0
    rec.patch_data_offset = r.pos
    r.read_exact(skip_off)
    rec.patch_data_size = skip_off


def read_entry(r, extra_mode):
    e = Entry()
    e.offset = r.pos
    e.raw24 = r.read_exact(24)
    e.raw10 = r.read_exact(10)
    e.file_size = struct.unpack_from('<I', e.raw24, 16)[0]
    e.b0, e.b1 = e.raw10[0], e.raw10[1]
    e.w1 = struct.unpack_from('<I', e.raw10, 2)[0] & 0x7FFFFFFF
    e.w2 = struct.unpack_from('<I', e.raw10, 6)[0] & 0x3FFFFFFF
    e.extra, e.alt_path = None, None
    if extra_mode:
        e.extra = r.read_exact(8)
        e.alt_path = r.lp_string()
    return e


# ---------------------------------------------------------------- lib.rs
def checksum_w1(data):
    w = 0
    for c in data:
        t = w ^ c
        w = ((t << 8) | (t >> 23)) & 0x7FFFFFFF
    return w


def checksum_w2(data):
    w = 0
    for c in data:
        t = w ^ c
        w = ((t << 8) | (t >> 22)) & 0x3FFFFFFF
    return w


def patch_file(p, rec, src, check_sum=True):
    if check_sum and rec.src_entries and rec.src_entries[0].w2 != 0:
        actual = checksum_w2(src)
        if actual != rec.src_entries[0].w2:
            raise ChecksumMismatch(rec.filename, rec.src_entries[0].w2, actual)
    try:
        ops = decompress(p.raw, rec.patch_data_offset, rec.patch_data_size,
                         max(rec.new_file_size * 4, 0x400000))
    except (RtpError, IndexError) as e:
        raise RtpError("decompression error for '%s': %s" % (rec.filename, e))
    out = apply_ops(src, ops, rec.new_file_size, rec.src_count)
    return bytes(out[:rec.new_file_size])


def added_file(p, rec):
    """(ext) Contents of a nibble-2 (ADD) record: the decompressed payload itself, checked against w1/w2."""
    data = decompress(p.raw, rec.patch_data_offset, rec.patch_data_size, max(rec.new_file_size * 4, 0x400000))
    e = rec.dst_entries[0] if rec.dst_entries else None
    ok = e is not None and len(data) == e.file_size and checksum_w1(data) == e.w1 and checksum_w2(data) == e.w2
    return data, ok


# ---------------------------------------------------------------- codec.rs
DIFF_MAGIC = 0xB59C
WINDOW_FLAG_8KB = 8


class BitIn:
    """MSB-first. pos = byte being consumed; bl = bits still available in buf[pos] (1..8)."""
    __slots__ = ('pos', 'end', 'bl')

    def __init__(self, offset, end):
        self.pos, self.end, self.bl = offset, end, 8

    def bit(self, buf):
        if self.pos >= self.end:
            raise RtpError('bitstream truncated')
        v = (buf[self.pos] >> (self.bl - 1)) & 1
        self.bl -= 1
        if self.bl == 0:
            self.pos += 1
            self.bl = 8
        return v

    def bits(self, n, buf):
        v = 0
        for _ in range(n):
            v = (v << 1) | self.bit(buf)
        return v


U64 = (1 << 64) - 1


class HuffTree:
    """Adaptive Huffman tree kept in a flat byte buffer with the DLL's field offsets (codec.rs)."""

    def r16u(self, off):
        m = self.m
        return m[off] | (m[off + 1] << 8)

    def r16s(self, off):
        v = self.r16u(off)
        return v - 0x10000 if v & 0x8000 else v

    def w16(self, off, val):
        v = val & 0xFFFF
        self.m[off] = v & 0xFF
        self.m[off + 1] = v >> 8

    def r32(self, off):
        m = self.m
        return m[off] | (m[off + 1] << 8) | (m[off + 2] << 16) | (m[off + 3] << 24)

    def w32(self, off, val):
        val &= 0xFFFFFFFF  # rtptool stores usize truncated to 4 bytes
        self.m[off:off + 4] = val.to_bytes(4, 'little')

    def __init__(self, esc_bits, num_levels, init_period, upd_period):
        alpha = 1 << esc_bits
        off_groupcnt = 0x34
        off_symtab = num_levels * 2 + 0x34
        off_slot = num_levels * 6 + 0x38
        off_weight = num_levels * 6 + 0x40 + alpha * 4
        off_limit = off_weight + 4 + alpha * 2
        size = off_limit + 0xC0 + 0x100
        self.m = bytearray(size)
        w16, w32 = self.w16, self.w32
        w16(0x32, init_period); w16(0x02, init_period); w16(0x00, init_period)
        w16(0x30, upd_period); w16(0x2e, upd_period); w16(0x2c, upd_period)
        w16(0x06, esc_bits); w16(0x04, num_levels)
        w32(0x0c, off_groupcnt); w32(0x20, off_symtab); w32(0x1c, off_slot)
        w32(0x18, off_weight); w32(0x14, off_limit); w32(0x10, off_limit)
        w16(0x0a, 1); w16(0x08, 1)
        w16(off_groupcnt, 2)
        for i in range(1, num_levels):
            w16(off_groupcnt + i * 2, 0)
        w32(off_symtab, off_slot)
        for i in range(1, num_levels + 1):
            w32(off_symtab + i * 4, off_slot + 8)
        wbase = off_weight + alpha * 2
        w32(off_slot, wbase)
        for i in range(1, alpha + 2):
            w32(off_slot + i * 4, wbase + 2)
        for j in range(alpha):
            w16(off_weight + j * 2, 0x8000)
        w16(off_weight + alpha * 2, 0)
        w16(off_weight + alpha * 2 + 2, 0)
        w16(0x24, alpha)
        lim = self.r32(0x10)
        for k in range(0x30):
            w32(lim + k * 4, 0)
        self.build_limits(0)

    def build_limits(self, start):
        gc, lim, num = self.r32(0x0c), self.r32(0x10), self.r16u(0x04)
        s3 = 2 if start == 0 else self.r16s(lim + (start - 1) * 8) * 2
        for level in range(start, num):
            s4 = s3 - self.r16s(gc + level * 2)
            self.w16(lim + level * 8, s4)
            s3 = s4 * 2
            self.w16(lim + level * 8 + 2, s3)
            self.w16(lim + level * 8 + 4, s4 * 4)
            self.w16(lim + level * 8 + 6, s4 * 16)

    def update_freq(self, sym):
        w = self.r32(0x18)
        cur = self.r16u(w + sym * 2)
        self.w16(w + sym * 2, cur + 1)
        cnt = self.r16s(0x00) - 1
        self.w16(0x00, cnt)
        return (cnt & 0xFFFF) == 0

    def add_symbol(self, newsym):
        w, slot, gc, st = self.r32(0x18), self.r32(0x1c), self.r32(0x0c), self.r32(0x20)
        iv = newsym * 2
        self.w16(w + iv, 1)
        n_slots = self.r16u(0x08)
        self.w32(slot + n_slots * 4, w + iv)
        n_slots += 1
        self.w16(0x08, n_slots)
        if n_slots != 2:
            n_groups, num = self.r16u(0x0a), self.r16u(0x04)
            if n_groups < num:
                u6 = (n_groups - 1) & 0xFFFF
                self.w16(0x0a, n_groups + 1)
            else:
                u6 = (n_groups - 2) & 0xFFFF
                while self.r16s(gc + u6 * 2) == 0:
                    u6 = (u6 - 1) & 0xFFFF
            self.w16(gc + u6 * 2, self.r16s(gc + u6 * 2) - 1)
            self.w16(gc + 2 + u6 * 2, self.r16s(gc + 2 + u6 * 2) + 2)
            self.w32(st + (u6 + 1) * 4, self.r32(st + (u6 + 1) * 4) - 4)
            for u in range(u6 + 2, num + 1):
                self.w32(st + u * 4, self.r32(st + u * 4) + 4)
            return u6
        return 0

    def rebuild(self):
        r16u, r16s, r32, w16, w32 = self.r16u, self.r16s, self.r32, self.w16, self.w32
        slot, symt, gc = r32(0x1c), r32(0x20), r32(0x0c)
        n_slots, upd, num = r16u(0x08), r16s(0x2c), r16u(0x04)
        maxw = 0
        w16(0x2c, upd - 1)
        # Block A: optionally halve weights, find max.
        for i in range(n_slots):
            p = r32(slot + i * 4)
            wv = r16u(p)
            if ((upd - 1) & 0xFFFF) == 0:
                wv >>= 1
                w16(p, wv)
            if maxw < wv:
                maxw = wv
        # Block B: bit-radix partition by weight descending.
        if maxw != 0:
            mask = 0x8000
            while (maxw & mask) == 0:
                mask = (mask >> 1) | 0x8000
            la = 0
            while la < n_slots:
                pcur = r32(slot + la * 4)
                if (r16u(pcur) & mask) == 0:
                    u17 = la + 1
                    ins = la
                    if n_slots <= u17:
                        break
                    u5 = ins
                    while u17 < n_slots:
                        pp = slot + u17 * 4
                        p9 = r32(pp)
                        u5 = ins
                        if (r16u(p9) & mask) != 0:
                            u5 = ins + 1
                            pcur_val = r32(slot + ins * 4)
                            w32(slot + ins * 4, p9)
                            w32(pp, pcur_val)
                        u17 += 1
                        ins = u5
                    if u5 != la:
                        la = u5 - 1
                    nm = mask >> 1
                    mask = nm | 0x8000
                    if nm & 1:
                        break
                else:
                    la += 1
        # Block C: group rebalance.
        la = 0
        n_groups = r16u(0x0a)
        ustk = (n_groups - 1) & 0xFFFF
        moved = 0
        if n_groups != 0:
            while True:
                pgc = gc + la * 2
                p2 = symt + la * 4
                g = r16u(pgc)
                if g == 0:
                    la += 1
                else:
                    p1 = r32(p2 + 4)
                    w_first = r16u(r32(r32(p2)))
                    w_last = r16u(r32((p1 - 4) & U64))
                    w_last2 = r16u(r32((p1 - 8) & U64))
                    if g < 3 or ((num - 1) & 0xFFFF) == la or w_first < w_last + w_last2:
                        # merge branch
                        p16 = p2 + 4
                        found = False
                        acc = r16u(r32((p1 - 4) & U64))
                        u17 = la + 2
                        while u17 < n_groups:
                            p4 = symt + u17 * 4
                            wv = r16s(r32(r32(p4)))
                            acc = (acc - wv) & 0xFFFF
                            gcnt17 = r16u(gc + u17 * 2)
                            wn = r16u(r32(r32(p4) + 4))
                            if gcnt17 > 1 and ((acc & 0x8000) != 0 or acc < wn):
                                found = True
                                break
                            u17 += 1
                        if not found:
                            la += 1
                        else:
                            w16(pgc, r16s(pgc) - 1)
                            moved += 1
                            la += 1
                            w32(p16, r32(p16) - 4)
                            w16(gc + la * 2, r16s(gc + la * 2) + 2)
                            w32(p2 + 8, r32(p2 + 8) + 4)
                            if la < ((u17 - 1) & 0xFFFF):
                                span = u17 - 1 - la
                                la += span
                                for _ in range(span):
                                    w32(p16 + 8, r32(p16 + 8) + 4)
                                    p16 += 4
                            w16(gc + la * 2, r16s(gc + la * 2) + 1)
                            w32(p16 + 4, r32(p16 + 4) + 4)
                            w16(gc + 2 + la * 2, r16s(gc + 2 + la * 2) - 2)
                            if r16s(gc + ustk * 2) == 0:
                                n_groups -= 1
                                w16(0x0a, n_groups)
                                ustk = (ustk - 1) & 0xFFFF
                            la = 0
                    else:
                        # simple branch
                        moved += 1
                        w16(pgc - 2, r16s(pgc - 2) + 1)
                        w16(pgc, r16s(pgc) - 3)
                        w16(gc + 2 + la * 2, r16s(gc + 2 + la * 2) + 2)
                        w32(p2, r32(p2) + 4)
                        w32(p2 + 4, r32(p2 + 4) - 8)
                        if ustk == la:
                            n_groups += 1
                            w16(0x0a, n_groups)
                            ustk = (ustk + 1) & 0xFFFF
                        la = 0
                if la >= n_groups:
                    break
        # Tail: adjust periods.
        if moved < 0x10:
            if moved < 8 and r16u(0x2e) != 1:
                w16(0x02, r16u(0x02) << 1)
                w16(0x2c, r16u(0x2c) >> 1)
                w16(0x2e, r16u(0x2e) >> 1)
        else:
            w16(0x02, r16u(0x32))
            w16(0x2e, r16u(0x30))
        w16(0x00, r16u(0x02))
        if r16u(0x2c) == 0:
            w16(0x2c, r16u(0x2e))

    def decode(self, bi, buf):
        if bi.pos >= bi.end:
            raise RtpError('bitstream truncated')
        bl = bi.bl
        val = ((1 << bl) - 1) & buf[bi.pos]
        idx = bl - 1
        tot = bl
        lim = self.r32(0x10)
        r16u = self.r16u
        if val < r16u(lim + idx * 8):
            while True:
                bi.pos += 1
                if bi.pos >= bi.end:
                    raise RtpError('bitstream truncated')
                idx += 8
                tot += 8
                val = (((val & 0xFF) << 8) | buf[bi.pos]) & 0xFFFF
                if val >= r16u(lim + idx * 8):
                    break
        idx -= 1
        cnt = (tot - 1) & 0xFF
        local3 = 0
        if cnt != 0:
            mlen = len(self.m)
            while True:
                lim_off = (lim + 2 + idx * 8) & U64
                threshold = r16u(lim_off) if lim_off < mlen - 1 else 0
                if val < threshold:
                    break
                idx -= 1
                cnt -= 1
                val >>= 1
                local3 += 1
                if cnt == 0:
                    break
        symt = self.r32(0x20)
        level = (idx + 1) & 0xFFFF
        slot_arr = self.r32(symt + level * 4)
        k = (val - self.r16s(lim + level * 8)) & 0xFFFF
        p = self.r32(slot_arr + k * 4)
        sym = ((p - self.r32(0x18)) >> 1) & 0xFFFF
        if local3 == 0:
            local3 = 8
            bi.pos += 1
        bi.bl = local3
        if self.update_freq(sym):
            self.rebuild()
            self.build_limits(0)
        if sym == r16u(0x24):  # escape: new literal in esc_bits raw bits
            raw = bi.bits(r16u(0x06), buf)
            self.build_limits(self.add_symbol(raw))
            return raw
        return sym


def decompress(data, offset, size, max_output):
    end = min(offset + size, len(data)) if size > 0 else len(data)
    if offset >= len(data):
        raise RtpError('offset 0x%x beyond data length %d' % (offset, len(data)))
    bi = BitIn(offset, end)
    magic = bi.bits(16, data)
    if magic != DIFF_MAGIC:
        raise RtpError('bad diff magic: 0x%04x (want 0x%04x)' % (magic, DIFF_MAGIC))
    use_raw = bi.bits(8, data)
    bi.bits(8, data)  # reserved
    init_period = bi.bits(12, data)
    upd_period = bi.bits(12, data)
    wflag = bi.bits(4, data)
    dist_bits = 7 if wflag == WINDOW_FLAG_8KB else 6
    lit_tree = HuffTree(8, 0x10, init_period, upd_period) if use_raw == 0 else None
    len_tree = HuffTree(6, 0x0C, init_period, upd_period)
    dist_tree = HuffTree(6, 0x0C, init_period, upd_period)
    out = bytearray()
    while len(out) < max_output:
        if bi.bit(data) == 0:
            out.append((lit_tree.decode(bi, data) if lit_tree else bi.bits(8, data)) & 0xFF)
        else:
            dist_lo = bi.bits(dist_bits, data)
            dist_hi = dist_tree.decode(bi, data)
            dist = (dist_hi << dist_bits) | dist_lo
            if dist == 0:
                break
            length = len_tree.decode(bi, data) & 0x7F
            back = dist + 1
            for _ in range(length):
                if len(out) >= max_output:
                    break
                pos = len(out)
                out.append(out[pos - back] if pos >= back else 0)
    decompress.consumed = bi.pos - offset  # (ext) bytes of payload used
    return bytes(out)


# ---------------------------------------------------------------- apply.rs
OPNAMES = {1: 'END', 2: 'SET_SOURCE', 3: 'COPY', 4: 'COPY+gap', 5: 'FLUSH', 6: 'POKE1', 7: 'POKE1xN',
           8: 'STORE', 9: 'TCOPY', 10: 'TCOPY+gap', 11: 'ZFILL', 12: 'ZFILL+gap', 13: 'POKE1xNvar',
           14: 'POKE1xN(0e)', 15: 'POKE16xN', 16: 'POKE32xN', 17: 'FILL1', 18: 'FILL2', 19: 'FILL4',
           20: 'FILL1+gap', 21: 'FILL2+gap', 22: 'FILL4+gap'}


class OpReader:
    def __init__(self, data):
        self.data, self.pos = data, 0

    def byte(self):
        if self.pos >= len(self.data):
            raise RtpError('opcode stream truncated')
        b = self.data[self.pos]
        self.pos += 1
        return b

    def bytes(self, n):
        if self.pos + n > len(self.data):
            raise RtpError('opcode stream truncated')
        s = self.data[self.pos:self.pos + n]
        self.pos += n
        return s

    def vli(self):
        return vli_read(self.byte)


def _s8(b):
    return b - 256 if b >= 128 else b


def apply_ops(src, ops, dest_size, src_count, trace=None):
    """Run a MODIFY opcode stream (apply.rs run_opcodes). trace: optional callable(text) (ext)."""
    r = OpReader(ops)
    out = bytearray(dest_size)
    st = {'pos': 0}
    poke = 0
    gaps, templates = [], []

    def grow(n):
        if n > len(out):
            out.extend(bytes(n - len(out)))

    def do_copy(advance, off, cnt):
        if advance > 0:
            gaps.append((st['pos'], advance))
            st['pos'] += advance
        p = st['pos']
        grow(p + cnt)
        chunk = src[off:min(off + cnt, len(src))] if off < len(src) else b''
        out[p:p + len(chunk)] = chunk
        st['pos'] = p + cnt

    def do_fill(seek, pattern, count):
        if seek > 0:
            gaps.append((st['pos'], seek))
            st['pos'] += seek
        p = st['pos']
        grow(p + count)
        if pattern and any(pattern):
            out[p:p + count] = (pattern * (count // len(pattern) + 1))[:count]
        st['pos'] = p + count

    def poke_delta(pos, width, delta):
        if pos < 0:
            return
        grow(pos + width)
        cur = int.from_bytes(out[pos:pos + width], 'little', signed=True)
        out[pos:pos + width] = ((cur + delta) & ((1 << (8 * width)) - 1)).to_bytes(width, 'little')

    while r.pos < len(ops):
        at = r.pos
        op = r.byte()
        if op not in OPNAMES:
            raise RtpError('unknown opcode 0x%02x at stream offset %d' % (op, at))
        if trace:
            trace('%08x out=%08x %s' % (at, st['pos'], OPNAMES[op]))
        if op == 1:
            break
        elif op == 2:
            r.vli()
            st['pos'] = 0
            poke = 0
        elif op in (3, 4):
            adv = r.vli() if op == 4 else 0
            if src_count >= 2:
                r.vli()
            off = r.vli()
            cnt = r.vli()
            if trace:
                trace('    adv=%d off=0x%x cnt=%d' % (adv, off, cnt))
            do_copy(adv, off, cnt)
        elif op == 5:
            if dest_size > st['pos']:
                gaps.append((st['pos'], dest_size - st['pos']))
            if trace:
                trace('    %d gaps, %d literal bytes' % (len(gaps), sum(g[1] for g in gaps)))
            for off, ln in gaps:
                grow(off + ln)
                out[off:off + ln] = r.bytes(ln)
            gaps.clear()
        elif op == 6:
            seek = r.vli()
            delta = _s8(r.byte())
            poke += seek
            poke_delta(poke, 1, delta)
        elif op in (7, 14):
            poke = 0
            delta = _s8(r.byte())
            for _ in range(r.vli()):
                poke += r.vli()
                poke_delta(poke, 1, delta)
        elif op == 8:
            if src_count >= 2:
                r.vli()
            off = r.vli()
            templates.append((off, r.vli()))
        elif op in (9, 10):
            adv = r.vli() if op == 10 else 0
            i = r.vli()
            if not 0 <= i < len(templates):
                raise RtpError('TCOPY: template index %d out of range' % i)
            do_copy(adv, *templates[i])
        elif op in (11, 12):
            seek = r.vli() if op == 12 else 0
            do_fill(seek, b'', r.vli())
        elif op == 13:
            poke = 0
            for _ in range(r.vli()):
                poke += r.vli()
                poke_delta(poke, 1, _s8(r.byte()))
        elif op in (15, 16):
            poke = 0
            w = 2 if op == 15 else 4
            delta = int.from_bytes(r.bytes(w), 'little', signed=True)
            for _ in range(r.vli()):
                poke += r.vli()
                poke_delta(poke, w, delta)
        else:  # 17..22 fills
            w = {17: 1, 18: 2, 19: 4, 20: 1, 21: 2, 22: 4}[op]
            seek = r.vli() if op >= 20 else 0
            pat = bytes(r.bytes(w))
            do_fill(seek, pat, r.vli())
    apply_ops.consumed = r.pos  # (ext)
    del out[dest_size:]
    return out


# ---------------------------------------------------------------- (ext) container location
def find_payload(data):
    """Payload offset. A Pocket Soft self-extractor ends with u32 payload_offset + b"DKNJ" (seen in all
    Starsiege patches); otherwise the first "K*" header that parses through to an EOF record."""
    if data[:2] == b'K*':
        return 0
    if len(data) >= 8 and data[-4:] == b'DKNJ':
        off = struct.unpack_from('<I', data, len(data) - 8)[0]
        if off < len(data) and data[off:off + 2] == b'K*':
            return off
    pos = data.find(b'K*')
    errors = []
    while pos >= 0:
        ver = struct.unpack_from('<H', data, pos + 2)[0] if pos + 4 <= len(data) else 0xFFFF
        if ver <= 0x0209:
            try:
                parse(data, pos)
                return pos
            except (RtpError, struct.error, IndexError, ValueError) as e:
                errors.append('0x%x: %s' % (pos, e))
        pos = data.find(b'K*', pos + 1)
    raise RtpError('no parsable "K*" payload found' + ('; tried ' + '; '.join(errors[:5]) if errors else ''))


def load_patch(path):
    data = open(path, 'rb').read()
    p = parse(data, find_payload(data))
    p.path = path
    return p


def match(rec, filt):
    return filt is None or filt.lower() in rec.filename.lower()


# ---------------------------------------------------------------- bin/rtpatch.rs
def cmd_inspect(p, verbose):
    h = p.header
    print('File   : %s (%d B)' % (p.path, p.file_size))
    tail = p.raw[p.end:]
    note = ' (u32 payload offset + "DKNJ" trailer)' if len(tail) == 8 and tail[4:] == b'DKNJ' else ''
    print('Payload: at file offset 0x%x, records end at 0x%x (+%d B after EOF record%s)'
          % (p.base, p.base + p.end, len(tail), note))
    print('Version: %d.%02d (0x%04x; rtptool prints hex bytes as %d.%02d)'
          % (h.version // 100, h.version % 100, h.version, h.version >> 8, h.version & 0xFF))
    print('Flags  : 0x%04x  ext_type 0x%08x  option 0x%04x  cmd 0x%04x  attrs 0x%04x'
          % (h.flags, h.ext_type_flags, h.option_flags, h.cmd_flags, h.default_attrs))
    print('Total  : %d (patch_total_size)  reserved a/b/c 0x%x/0x%x/0x%x  combine %s'
          % (h.patch_total_size, h.reserved_a, h.reserved_b, h.reserved_c, h.combine_mode_id))
    print('ExtraMd: %s' % h.extra_mode)
    print('Dirs   : %d' % len(p.dirs))
    print('Records: %d' % len(p.records))
    if h.script is not None:
        print('Script : %d commands, %d B at payload 0x%x (lead byte %d)' % (h.script_count, len(h.script),
              h.script_offset, h.script_lead))
    if verbose:
        if h.script is not None:
            print('  ' + ''.join(chr(b) if 32 <= b < 127 else '|' for b in h.script))
        for i, d in enumerate(p.dirs):
            print('  dir[%d] = %r' % (i, d))
    print()
    counts = {}
    for rec in p.records:
        counts[rec.type_name] = counts.get(rec.type_name, 0) + 1
    for t in sorted(counts):
        print('  %-7s: %d' % (t, counts[t]))
    if verbose:
        print()
        for rec in p.records:
            size = '%10d B' % rec.new_file_size if rec.new_file_size else ' ' * 12
            diff = ' diff=%d' % rec.patch_data_size if rec.patch_data_size else ''
            print('  [%-6s] %s%s  %s' % (rec.type_name, size, diff, rec.filename))


def cmd_list(p, rtype):
    print('%-8s %10s  %10s  filename' % ('type', 'dest_size', 'diff_size'))
    print('-' * 60)
    for rec in p.records:
        if rtype != 'all' and rec.type_name.lower() != rtype:
            continue
        size = '%10d' % rec.new_file_size if rec.new_file_size else ' ' * 10
        diff = '%10d' % rec.patch_data_size if rec.patch_data_size else ' ' * 10
        print('%-8s %s  %s  %s' % (rec.type_name, size, diff, rec.filename))


def fmt_entry(e):
    s = 'size=%d b0=%d b1=%d w1=0x%08x w2=0x%08x d24=%s' % (e.file_size, e.b0, e.b1, e.w1, e.w2, e.raw24.hex())
    if e.extra is not None:
        s += ' ts=%s alt=%r' % (e.extra.hex(), e.alt_path)
    return s


def cmd_records(p):
    print('payload at file 0x%x; offsets below are payload-relative' % p.base)
    prev = p.header.size
    if p.dirs:
        print('dirs: %r' % p.dirs)
    for i, rec in enumerate(p.records):
        print('#%d %s 0x%06x-0x%06x hdr=0x%04x opt=0x%04x %r' % (i, rec.type_name, rec.start, rec.end,
              rec.rec_flags, rec.option_flags, rec.filename))
        f = []
        for k in ('seek', 'chk', 'disk_idx', 'attrs', 'mkdir', 'unk4', 'src_path', 'dst_path'):
            v = getattr(rec, k)
            if v is not None:
                f.append('%s=%s' % (k, hex(v) if isinstance(v, int) else v))
        print('   meta=%s mod=0x%04x src_count=%d %s' % (rec.metadata.hex(), rec.file_mod_flags,
              rec.src_count, ' '.join(f)))
        for e in rec.src_entries:
            print('   src: ' + fmt_entry(e))
        for e in rec.dst_entries:
            print('   dst: ' + fmt_entry(e))
        if rec.patch_data_size:
            print('   data 0x%06x +%d' % (rec.patch_data_offset, rec.patch_data_size))
        if rec.seek is not None and p.dirs:  # (ext)
            print('   dir index %s -> %r' % (rec.seek, p.dirs[rec.seek] if 0 <= rec.seek < len(p.dirs) else '?'))
        prev = rec.end
    print('EOF record at 0x%06x; %d bytes follow (to file offset 0x%x)' % (prev, len(p.raw) - p.end,
          p.base + len(p.raw)))


def cmd_hexdump(p, off, n):
    d = p.raw[off:off + n]
    for i in range(0, len(d), 16):
        c = d[i:i + 16]
        print('%08x  %-48s %s' % (off + i, c.hex(' '), ''.join(chr(b) if 32 <= b < 127 else '.' for b in c)))


def safe_name(name):
    s = name.replace('\\', '_').replace('/', '_')
    return s if s not in ('', '.', '..') else '_'


def cmd_extract(p, out, filt, new_only):
    os.makedirs(out, exist_ok=True)
    adds = [r for r in p.records if r.has_file() and match(r, filt)]
    if adds:  # (ext)
        print('Writing %d ADD (nibble 2) files to %s/files/' % (len(adds), out))
        for rec in adds:
            data, ok = added_file(p, rec)
            dest = os.path.join(out, 'files', safe_name(rec.filename))
            os.makedirs(os.path.dirname(dest), exist_ok=True)
            open(dest, 'wb').write(data)
            print('  %s -> %s (%d B, w1/w2 %s) sha1 %s' % (rec.filename, dest, len(data), 'OK' if ok else 'MISMATCH',
                  hashlib.sha1(data).hexdigest()))
    if new_only:
        recs = [r for r in p.records if r.rec_type == 3 and match(r, filt)]
        print('NEW records (%d): rtptool treats these as having no inline data' % len(recs))
        lines = '# NEW files in %s\n# filename\texpected_size\n' % p.path
        for rec in recs:
            print('  %10d B  %s' % (rec.new_file_size, rec.filename))
            lines += '%s\t%d\n' % (rec.filename, rec.new_file_size)
        meta = os.path.join(out, '.new_files.txt')
        open(meta, 'w').write(lines)
        print('Metadata -> %s' % meta)
        return
    recs = [r for r in p.records if r.has_diff() and match(r, filt)]
    print('Extracting %d compressed diffs to %s/' % (len(recs), out))
    for rec in recs:
        dest = os.path.join(out, safe_name(rec.filename))
        diff = p.raw[rec.patch_data_offset:rec.patch_data_offset + rec.patch_data_size]
        open(dest + '.diff', 'wb').write(diff)
        try:  # (ext) decompressed opcode stream
            ops = decompress(p.raw, rec.patch_data_offset, rec.patch_data_size,
                             max(rec.new_file_size * 4, 0x400000))
            open(dest + '.ops', 'wb').write(ops)
            extra = ', ops %d B (used %d of %d compressed B)' % (len(ops), decompress.consumed,
                                                                 rec.patch_data_size)
        except (RtpError, IndexError) as e:
            extra = ', decompress failed: %s' % e
        print('  %s -> %s.diff (%d B)%s' % (rec.filename, dest, rec.patch_data_size, extra))


def cmd_ops(p, filt, maxn):
    recs = [r for r in p.records if r.has_diff() and match(r, filt)]
    for rec in recs:
        ops = decompress(p.raw, rec.patch_data_offset, rec.patch_data_size, max(rec.new_file_size * 4, 0x400000))
        print('== %s: %d opcode bytes, dest %d B' % (rec.filename, len(ops), rec.new_file_size))
        lines = []
        apply_ops(b'', ops, rec.new_file_size, rec.src_count, trace=lines.append)
        for l in lines[:maxn]:
            print(l)
        if len(lines) > maxn:
            print('... %d more lines' % (len(lines) - maxn))
        print('stream used %d of %d bytes' % (apply_ops.consumed, len(ops)))


def cmd_apply(p, source, output, filt, out_file, no_checksum):
    recs = [r for r in p.records if (r.has_diff() or r.has_file()) and match(r, filt)]
    if not recs:
        print('No MODIFY/ADD records match.')
        return 0
    if out_file and len(recs) > 1:
        sys.exit('error: --out-file requires --file to match exactly one record')
    os.makedirs(output, exist_ok=True)
    print('Applying %d MODIFY/ADD record(s):\n  source : %s\n  output : %s\n' % (len(recs), source, output))
    ok = skip = err = bad = 0
    for rec in recs:
        rel = rec.filename.replace('\\', os.sep)
        if os.path.isabs(rel) or '..' in rel.split(os.sep):
            print('  [ERR]   %s -- unsafe path' % rec.filename); err += 1; continue
        src_path = os.path.join(source, rel)
        dst_path = out_file or os.path.join(output, rel)
        if rec.has_file():  # (ext) new file, no source needed
            data, good = added_file(p, rec)
            if not good and not no_checksum:
                print('  [ERR]   %s -- ADD record does not match its w1/w2' % rec.filename); err += 1; continue
            os.makedirs(os.path.dirname(dst_path) or '.', exist_ok=True)
            open(dst_path, 'wb').write(data)
            print('  [ADD]   %s  %d B  (%s)  sha1 %s  w1/w2 %s' % (rec.filename, len(data), dst_path,
                  hashlib.sha1(data).hexdigest(), 'OK' if good else 'MISMATCH'))
            bad += 0 if good else 1
            ok += 1
            continue
        if not os.path.exists(src_path):
            # (ext) case-insensitive lookup, the patches come from a Windows file system
            d, b = os.path.split(src_path)
            hit = [n for n in (os.listdir(d) if os.path.isdir(d) else []) if n.lower() == b.lower()]
            if not hit:
                print('  [SKIP]  %s -- source not found: %s' % (rec.filename, src_path)); skip += 1; continue
            src_path = os.path.join(d, hit[0])
        if os.path.realpath(dst_path) == os.path.realpath(src_path):
            print('  [ERR]   %s -- output would overwrite the source' % rec.filename); err += 1; continue
        src = open(src_path, 'rb').read()
        try:
            out = patch_file(p, rec, src, not no_checksum)
        except ChecksumMismatch as e:
            print('  [SKIP]  %s -- CRC mismatch (expected 0x%08x, got 0x%08x); use --no-checksum to apply anyway'
                  % (e.filename, e.expected, e.actual)); skip += 1; continue
        except RtpError as e:
            print('  [ERR]   %s -- %s' % (rec.filename, e)); err += 1; continue
        os.makedirs(os.path.dirname(dst_path) or '.', exist_ok=True)
        open(dst_path, 'wb').write(out)
        # (ext) verify the result against the destination entry
        chk = ''
        if rec.dst_entries:
            d = rec.dst_entries[0]
            good = len(out) == d.file_size and checksum_w1(out) == d.w1 and checksum_w2(out) == d.w2
            chk = '  dst size/w1/w2 %s' % ('OK' if good else 'MISMATCH')
            if not good:
                bad += 1
        print('  [OK]    %s  %d B -> %d B  (%s)  sha1 %s%s' % (rec.filename, len(src), len(out), dst_path,
              hashlib.sha1(out).hexdigest(), chk))
        ok += 1
    print('\nDone: %d patched, %d skipped, %d errors, %d results not matching the destination entry'
          % (ok, skip, err, bad))
    return 1 if err or bad else 0


def main(argv):
    if len(argv) < 2 or argv[0] in ('-h', '--help'):
        sys.exit(__doc__.split('\nrtptool licence')[0])
    cmd, path, rest = argv[0], argv[1], argv[2:]

    def opt(*names, default=None):
        for n in names:
            if n in rest:
                i = rest.index(n); v = rest[i + 1]; del rest[i:i + 2]; return v
        return default

    def flag(*names):
        hit = any(n in rest for n in names)
        rest[:] = [a for a in rest if a not in names]
        return hit

    p = load_patch(path)
    if cmd == 'inspect':
        cmd_inspect(p, flag('-v', '--verbose'))
    elif cmd == 'list':
        cmd_list(p, opt('-t', '--record-type', default='all').lower())
    elif cmd == 'records':
        cmd_records(p)
    elif cmd == 'hexdump':
        cmd_hexdump(p, int(rest[0], 0), int(rest[1], 0) if len(rest) > 1 else 256)
    elif cmd == 'extract':
        filt = opt('-f', '--file'); out = opt('-o', '--out', default='.')
        cmd_extract(p, out, filt, flag('--new-only'))
    elif cmd == 'ops':
        filt = opt('-f', '--file'); cmd_ops(p, filt, int(opt('--max', default='200')))
    elif cmd == 'apply':
        source = opt('-s', '--source'); output = opt('-o', '--output')
        filt = opt('-f', '--file'); out_file = opt('--out-file')
        if not source or not output:
            sys.exit('apply needs --source DIR --output DIR')
        return cmd_apply(p, source, output, filt, out_file, flag('--no-checksum'))
    else:
        sys.exit('unknown command %r' % cmd)
    return 0


if __name__ == '__main__':
    try:
        sys.exit(main(sys.argv[1:]))
    except RtpError as e:
        sys.exit('error: %s' % e)

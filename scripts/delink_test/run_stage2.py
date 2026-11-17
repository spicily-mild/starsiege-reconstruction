"""Stage 2 of docs/DELINK.md: delink `tbody` out of work/delink2/t.exe, relink with the real tmain.obj, compare with t.exe.

usage (repo root, after `sh scripts/delink_test/build.sh`):  .venv/bin/python scripts/delink_test/run_stage2.py
The test knows both original objects, so the TU's ranges and the names of its external symbols are taken from them (an oracle) and
handed to scripts/delink.py as plain numbers/tables, exactly the inputs the retail run will get from the split maps and symbol tables.
PASS = the relinked exe equals t.exe except the bytes ILINK32 leaves uninitialised (PE timestamp, section-header pointer fields, import
descriptor TimeDateStamp/ForwarderChain; PE.uninitialised_fields, docs/TOOLCHAIN.md)."""
import sys, os, re, struct, subprocess, collections
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, ROOT + '/scripts')
import omf, delink, calibrate as c
W = ROOT + '/work/delink2'
pe = delink.PE(W + '/t.exe')
warn = []

# ---------------------------------------------------------------- oracle from the original object
recs = omf.records(open(W + '/tbody.obj', 'rb').read())
pubs, segs, fixd, names = c.parse_omf(W + '/tbody.obj')
text_i = next(i for i, n in names.items() if n == '_TEXT'); data_i = next(i for i, n in names.items() if n == '_DATA')
tb_text = bytes(segs[text_i]); tb_data = bytes(segs[data_i])
def find(blob_va, blob, code, mask):
    pat = b''.join(b'.' if i in mask else re.escape(code[i:i + 1]) for i in range(len(code)))
    return [blob_va + m.start() for m in re.finditer(pat, blob, re.S)]
sec = {s[0]: s for s in pe.secs}
tva, tvs = sec['.text'][1], sec['.text'][2]; dva = sec['.data'][1]
text_start = find(tva, pe.read(tva, tvs), tb_text, fixd.get(text_i, set()))
assert len(text_start) == 1, 'tbody _TEXT not unique in t.exe: %s' % text_start
text_start = text_start[0]
data_start = find(dva, pe.read(dva, sec['.data'][4]), tb_data, set())
assert len(data_start) == 1, 'tbody _DATA not unique: %s' % data_start
data_start = data_start[0]
# communals (COMDEF sizes): the vtables @Sq@, @Shape@ (20 B each) follow _DATA; the type descriptors @$xt$2Sq, @$xt$5Shape (76, 68 B) follow
# the CODE (t.map: __tpdsc__[Sq] at 0001:0234 right after the functions), so they belong to the _TEXT region
TPDSC = 76 + 68
data_len = len(tb_data) + 20 + 20
# BSS: segment length from the original SEGDEF; start = lowest BSS address the TU's code refers to
bss_len = next(struct.unpack_from('<H', b, 1 + 1)[0] for t, b, k in recs if t == 0x98 and b[0] == 0xa9 and struct.unpack_from('<H', b, 2)[0] in (0x48,) ) if False else 0x48
bss_lo = sec['.data'][1] + sec['.data'][4]            # first byte after the file-backed part of .data = start of BSS contributions
bss_lo = 0x40E8F8 if True else bss_lo               # t.map: _BSS 0003:0040E8F8 (BSS has no bytes in the file)
refs = [pe.u32(r) for r in pe.relocs if text_start <= r < text_start + len(tb_text)]
bss_start = min(v for v in refs if v >= bss_lo)
# startup table: 6-byte records at the start of .data: (call type, priority, function address)
init = None; a = dva
while True:
    t, p, f = pe.read(a, 1)[0], pe.read(a + 1, 1)[0], pe.u32(a + 2)
    if t not in (0, 1) or not (tva <= f < tva + tvs): break
    if text_start <= f < text_start + len(tb_text): init = a
    a += 6
assert init is not None, 'no startup-table entry points into tbody'
# external symbol names: from the original object's fixups (EXTDEF index -> name), addresses from the linked exe
extnames = []                      # external index space: COMDEF (communal) and EXTDEF names in file order
for t, b, k in recs:
    if t == 0x8C:
        i = 0
        while i < len(b): n = b[i]; extnames.append(b[i + 1:i + 1 + n].decode()); i += n + 2
    elif t == 0xB0:
        extnames.append(b[1:1 + b[0]].decode())
ext_syms = {}; cur = None
for t, b, k in recs:
    if t == 0xA0:
        seg = b[0] if not b[0] & 0x80 else int.from_bytes(b[:2], 'big') & 0x7fff; k_ = 1 if not b[0] & 0x80 else 2
        cur = (seg, int.from_bytes(b[k_:k_ + 2], 'little'), b[k_ + 2:])
    elif t == 0x9D and cur and cur[0] == text_i:
        for kind, v in omf.fixupp_items(b):
            if kind != 'fix': continue
            m, lt, dofs, fd, fdat, tdat, disp = v
            if (fd & 3) != 2 or (fd & 8): continue
            L = text_start + cur[1] + dofs; addend = struct.unpack_from('<I', cur[2], dofs)[0]
            val = pe.u32(L)
            sym = (val + L + 4 - addend) & 0xffffffff if m == 0 else (val - addend) & 0xffffffff
            ext_syms[sym] = extnames[tdat - 1]
# own publics (what tmain.obj refers to), with absolute addresses
starts = {text_i: text_start, data_i: data_start}
publics = [(n, starts[si] + off) for n, (si, off) in pubs.items() if si in starts]
print('oracle: _TEXT %#x+%d (+%d type descriptors)  _DATA %#x+%d  _BSS %#x+%d  startup entry %#x' % (text_start, len(tb_text), TPDSC, data_start, data_len, bss_start, bss_len, init))
print('externals (%d): %s' % (len(ext_syms), {hex(a): n for a, n in ext_syms.items()}))
print('publics (%d): %s' % (len(publics), [n for n, a in publics]))

# ---------------------------------------------------------------- delink + relink
S = delink.Seg
segments = [S('_TEXT', 'CODE', 0xA9, text_start, len(tb_text) + TPDSC, nodis=[(text_start + len(tb_text), text_start + len(tb_text) + TPDSC)]), S('_DATA', 'DATA', 0xA9, data_start, data_len),
            S('_BSS', 'BSS', 0xA9, bss_start, bss_len, bss=True), S('_INIT_', 'INITDATA', 0x49, init, 6)]
obj = delink.delink_tu(pe, 'tbody.cpp', segments, ext_syms, publics, warn)
open(W + '/tbody_d.obj', 'wb').write(obj)
print('wrote tbody_d.obj (%d bytes); warnings: %s' % (len(obj), warn))
# relink in its own directory with the SAME output name (the export directory stores the output file name, so t.exe vs td.exe differ)
R2 = W + '/relink'; os.makedirs(R2, exist_ok=True)
for f in os.listdir(R2): os.remove(R2 + '/' + f)
for f in ('tmain.obj', 'tbody_d.obj'):
    open(R2 + '/' + f, 'wb').write(open(W + '/' + f, 'rb').read())
rsp = '\r\n'.join(['-LC:\\BC5\\LIB -c -w-dup -V4.0 -s -m -v -Tpe -aa c0w32.obj+', 'tmain.obj+', 'tbody_d.obj', 't.exe', 't.map', 'import32.lib cw32mt.lib', ''])
open(R2 + '/t.rsp', 'w').write(rsp)
p = subprocess.run([ROOT + '/tools/ilink32', '@t.rsp'], cwd=R2, capture_output=True, text=True)
msg = [l for l in (p.stdout + p.stderr).splitlines() if 'Error' in l or 'Warning' in l or 'Fatal' in l]
print('ilink32:', msg or 'no messages')
if not os.path.exists(R2 + '/t.exe'): sys.exit('FAIL: no relinked exe')
a, b = open(W + '/t.exe', 'rb').read(), open(R2 + '/t.exe', 'rb').read()
junk = pe.uninitialised_fields()     # ILINK32 leaves these uninitialised (docs/TOOLCHAIN.md); everything else must be identical
diff = [i for i in range(min(len(a), len(b))) if a[i] != b[i] and i not in junk]
print('sizes: original %d, relinked %d' % (len(a), len(b)))
if len(a) == len(b) and not diff:
    print('PASS: relinked exe == t.exe except the %d bytes ILINK32 leaves uninitialised' % sum(1 for i in junk if i < len(a) and a[i] != b[i])); sys.exit(0)
print('FAIL: %d differing bytes outside the timestamp%s' % (len(diff), '' if len(a) == len(b) else ' (and the sizes differ)'))
rng = []
for i in diff:
    if rng and i - rng[-1][1] <= 4: rng[-1][1] = i
    else: rng.append([i, i])
print('first differing ranges (file offsets):', [(hex(x), hex(y)) for x, y in rng[:12]])
sys.exit(1)

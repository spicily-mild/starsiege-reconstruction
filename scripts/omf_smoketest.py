"""Stage 1 of docs/DELINK.md: does ILINK32 accept objects written by scripts/omf.py, and does it relocate them correctly?

usage: python3 -I scripts/omf_smoketest.py            (needs BC5 under Wine, tools/ilink32; works in work/omf_test/)
Writes two tiny objects from scratch (16-bit and 32-bit OMF record forms; the 32-bit one has a 128 KB code segment, as the
retail code segment needs), links each with ILINK32, and checks the PE: section sizes, the entry point from MODEND, the
absolute address written into the code, the data bytes, and the single `.reloc` entry for the one absolute pointer.
Known linker behaviour seen here: with no `_INIT_`/`_EXIT_` segments the first 8 bytes of `.data` are a copy of the first 8
(relocated) bytes of `.text`; retail's `.data` starts with the startup tables instead."""
import sys, os, struct, subprocess, shutil
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts'); import omf
W = ROOT + '/work/omf_test'; shutil.rmtree(W, ignore_errors=True); os.makedirs(W)
fails = 0
def make(big):
    n = 0x20000 if big else 0x40
    o = omf.theadr('x.obj') + omf.lnames(['_TEXT', 'CODE', '', '_DATA', 'DATA', 'DGROUP', '_BSS', 'BSS'])
    o += omf.segdef(0xA9, n, 1, 2, 3, big=big) + omf.segdef(0xA9, 16, 4, 5, 3, big=big) + omf.segdef(0xA9, 4, 7, 8, 3, big=big)
    o += omf.grpdef(6, [2, 3]) + omf.pubdef(0, 1, [('_start', 0, 0)], big=big)
    o += omf.ledata(1, 0, b'\xb8\x00\x00\x00\x00\xc3', big=big)
    o += omf.fixupp32([(1, 9, 1, 5, None, 0, 2, None)])           # absolute 32-bit pointer to _DATA+0 at code+1
    if big: o += omf.ledata(1, 0x10000, b'\x90\x90\xc3', big=big)
    o += omf.ledata(2, 0, b'ABCDEFGHIJKLMNOP', big=big)
    return o + omf.encode(0x8B if big else 0x8A, bytes([0xC1, 0x50, 1]) + (b'\0\0\0\0' if big else b'\0\0'))
def check(ok, msg):
    global fails
    print(('PASS  ' if ok else 'FAIL  ') + msg); fails += not ok
for big in (False, True):
    tag = 'big' if big else 'small'
    open('%s/x_%s.obj' % (W, tag), 'wb').write(make(big))
    subprocess.run([ROOT + '/tools/ilink32', '-LC:\\BC5\\LIB', '-Tpe', '-aa', '-c', '-x', '-s', 'x_%s.obj,' % tag, 'x_%s.exe,' % tag, ','],
                   cwd=W, capture_output=True, text=True)
    p = '%s/x_%s.exe' % (W, tag)
    if not os.path.exists(p): check(False, tag + ': no exe produced'); continue
    d = open(p, 'rb').read(); pe = struct.unpack_from('<I', d, 0x3c)[0]
    ns = struct.unpack_from('<H', d, pe + 6)[0]; opt = struct.unpack_from('<H', d, pe + 20)[0]
    sec = {}
    for i in range(ns):
        o = pe + 24 + opt + 40 * i; nm = d[o:o + 8].rstrip(b'\0').decode(); vs, va, rs, rp = struct.unpack_from('<IIII', d, o + 8); sec[nm] = (va, vs, rs, rp)
    ep = struct.unpack_from('<I', d, pe + 24 + 16)[0]
    tva, tvs, trs, trp = sec['.text']; dva, dvs, drs, drp = sec['.data']
    check(set(sec) >= {'.text', '.data', '.reloc'}, tag + ': sections ' + ','.join(sec))
    check(tvs >= (0x20000 if big else 0x40), tag + ': .text size %#x' % tvs)
    check(ep == tva, tag + ': entry point %#x = start of .text (MODEND start address)' % ep)
    imm = struct.unpack_from('<I', d, trp + 1)[0]; data_va = 0x400000 + dva + 8      # _DATA sits 8 bytes into .data (see note)
    check(imm == data_va, tag + ': absolute pointer in code = %#x (expected %#x)' % (imm, data_va))
    check(d[drp + 8: drp + 24] == b'ABCDEFGHIJKLMNOP', tag + ': data bytes')
    if big: check(d[trp + 0x10000: trp + 0x10003] == b'\x90\x90\xc3', tag + ': code at +0x10000 (32-bit offsets work)')
    ra, rsz = struct.unpack_from('<II', d, pe + 24 + 96 + 5 * 8)
    rr = [sec[k][3] for k in sec if k == '.reloc'][0]; pg, bs = struct.unpack_from('<II', d, rr); ent = struct.unpack_from('<H', d, rr + 8)[0]
    check(bs == 0xc and ent >> 12 == 3 and 0x400000 + pg + (ent & 0xfff) == 0x400000 + tva + 1, tag + ': one HIGHLOW .reloc entry for the pointer')
print('stage 1 (OMF writer -> ILINK32): ' + ('PASS' if not fails else '%d FAIL' % fails)); sys.exit(1 if fails else 0)

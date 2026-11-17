"""Assemble every Tribes .asm with TASM32 (tools/tasm32) and look for its code/data in the retail exe.

usage: python3 -I scripts/calibrate_asm.py [--only SUBSTR]      (writes tables/asm_scan_retail.csv, objects in work/asm/)
Flags are BORLAND.MAK's ASMFLAGS: /t /m /ml /z /zi /w-MCP /DBORLAND.  Include directories: every darkstar/**/inc plus
program/inc. The project's assembler is TASM 5.2; types.inc was written for TASM 5.0 where `EXTERNDEF` was not a keyword,
so a patched copy (that one line removed) is searched first (work/asm/shim/types.inc) instead of editing the Tribes tree.
Each non-empty segment is parsed (OMF) and searched in the retail `.text` (code segments) or `.data` (others) with
relocation holes as wildcards: a unique hit means the file was linked into retail with exactly these bytes."""
import sys, os, re, csv, glob, subprocess, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import calibrate as c
ROOT = c.ROOT; W = ROOT + '/work/asm'; os.makedirs(W + '/shim', exist_ok=True)
only = sys.argv[sys.argv.index('--only') + 1] if '--only' in sys.argv else ''
# shim for types.inc (TASM 5.2 has EXTERNDEF as a keyword)
src = open(ROOT + '/tribes/darkstar/Core/inc/types.inc', encoding='latin1').read().replace('EXTERNDEF       equ     GLOBAL', '')
open(W + '/shim/types.inc', 'w', encoding='latin1').write(src)
# TASM crashes with more than ~13 /i directories, so only directories that hold .inc files are passed
incdirs = sorted({os.path.dirname(f) for f in glob.glob(ROOT + '/tribes/**/*.inc', recursive=True)
                  if not any(x in f for x in ('/Tools/', '/obs/', '/obsolete/', '/3DMax/'))})
incs = ['shim'] + [os.path.relpath(p, W).replace('/', '\\') for p in incdirs]
d, secs = c.load_exe()
reg = {}
for b, sz, rp in secs: reg[b] = (sz, rp)
text = (0x401000, d[reg[0x401000][1]:reg[0x401000][1] + reg[0x401000][0]])
dat = (0x6b4000, d[reg[0x6b4000][1]:reg[0x6b4000][1] + reg[0x6b4000][0]])
files = [f for f in sorted(glob.glob(ROOT + '/tribes/darkstar/**/*.asm', recursive=True) + glob.glob(ROOT + '/tribes/program/**/*.asm', recursive=True))
         if not any(x in f for x in ('/Tools/', '/obs/', '/obsolete/', '/3DMax/', '/gfxtest/')) and only in f]
rows = []
for f in files:
    nm = os.path.basename(f)[:-4]; obj = '%s/%s.obj' % (W, nm)
    if os.path.exists(obj): os.remove(obj)
    cmd = [ROOT + '/tools/tasm32', '/t', '/m', '/ml', '/z', '/zi', '/w-MCP', '/DBORLAND'] + ['/i' + i for i in incs] + [os.path.relpath(f, W).replace('/', '\\') + ',', nm + '.obj']
    p = subprocess.run(cmd, cwd=W, capture_output=True, text=True, timeout=120)
    if not os.path.exists(obj):
        err = next((l for l in p.stdout.splitlines() if '**Error**' in l or '**Fatal**' in l), 'failed').strip()
        rows.append([os.path.relpath(f, ROOT + '/tribes'), '', 0, '', 0, '', 'ASM-FAIL: ' + err[:100]]); continue
    pubs, segs, fix, names = c.parse_omf(obj)
    for si, sn in names.items():
        code = bytes(segs.get(si, b''))
        if len(code) < 8 or sn.startswith('$$B'): continue
        mask = fix.get(si, set())
        pat = b''.join(b'.' if i in mask else re.escape(code[i:i + 1]) for i in range(len(code)))
        for sec, (base, blob) in (('.text', text), ('.data', dat)):
            hits = [base + m.start() for m in re.finditer(pat, blob, re.S)]
            if hits: break
        rows.append([os.path.relpath(f, ROOT + '/tribes'), sn, len(code), sec if hits else '', len(hits), hex(hits[0]) if hits else '', ''])
with open(ROOT + '/tables/asm_scan_retail.csv', 'w', newline='') as fh:
    w = csv.writer(fh, lineterminator='\n'); w.writerow(['file', 'segment', 'size', 'section', 'hits', 'addr', 'note']); w.writerows(rows)
fail = sum(1 for r in rows if r[6]); ok = [r for r in rows if r[4] == 1]; none = [r for r in rows if not r[6] and r[4] == 0]
print('%d asm files: %d failed to assemble; segments found uniquely in retail: %d (%d bytes); not found: %d; ambiguous: %d'
      % (len(files), fail, len(ok), sum(r[2] for r in ok), len(none), sum(1 for r in rows if r[4] > 1)))
for r in rows:
    print('  %-44s %-10s %6s B  %-6s %s %s' % (r[0][-44:], r[1], r[2], r[3], ('hit ' + r[5]) if r[4] == 1 else ('%d hits' % r[4] if r[4] else '-'), r[6]))

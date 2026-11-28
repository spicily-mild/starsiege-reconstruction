"""List the direct call targets of a retail range: in which swapped file each lies and its name in the last relink map.

usage: .venv/bin/python -I scripts/twin_calls.py 0xSTART BYTES [OBJ]
  A target inside a swapped file must be declared with that real name (exact mangling) in a partial file; a target in delinked
  code takes any name. With OBJ (a compiled partial object): also warn when one of OBJ's publics has a name that already exists in
  the relink map (a collision makes the relink resolve the real symbol's references to your function: batch 1, 0x50050c).
From the integration agent's calls.sh (seventeenth session, 2026-11-20); recipe work/twins/integrate.md.
"""
import sys, os, csv, re, subprocess
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
try: import capstone                    # plain python3 has no capstone: run this tool again under .venv (2026-11-28)
except ImportError:
    import os as _os, sys as _sys
    _d = _os.path.dirname(_os.path.abspath(__file__)); _v = [p for p in (_d + '/../.venv/bin/python', _d + '/../../.venv/bin/python') if _os.path.exists(p)]
    if not _v or _sys.prefix != _sys.base_prefix: raise
    _os.execv(_v[0], [_v[0]] + (['-I'] if _sys.flags.isolated else []) + _sys.argv)
import calibrate as c, capstone
a0, n = int(sys.argv[1], 16), int(sys.argv[2], 0)
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
sw = [(int(r['text_start'], 16), int(r['text_end'], 16), r['file']) for r in csv.DictReader(open(ROOT + '/tables/split_verified.csv'))]
mp = {}
allnames = []
for l in open(ROOT + '/work/retail_relink/x.map', errors='replace'):
    m = re.match(r'\s*0001:([0-9A-Fa-f]{8})\s+(\S.*)$', l)
    if m:
        a, nm = int(m.group(1), 16) + 0x401000, m.group(2).strip()
        allnames.append((a, nm))
        if a not in mp or ('(' in nm and '(' not in mp[a]): mp[a] = nm   # prefer a demangled function name over @C.. labels
seen = set()
for ins in md.disasm(c.retail_bytes(c.load_exe(), a0, n), a0):
    if ins.mnemonic == 'call' and ins.op_str.startswith('0x'):
        t = int(ins.op_str, 16)
        if t in seen: continue
        seen.add(t)
        f = [x[2] for x in sw if x[0] <= t < x[1]]
        print(f"{t:#x}  {'SWAPPED ' + f[0] if f else 'delinked':60}  {mp.get(t, '-') if f else ''}")
if len(sys.argv) > 3:
    pubs = c.parse_omf(sys.argv[3])[0]          # publics DEFINED by the object (not its externals)
    for p in pubs:
        cls = re.match(r'@((?:\w+@)+)', p)
        if cls:
            cn = cls.group(1).rstrip('@').replace('@', '::')
            hit = [(a, x) for a, x in allnames if x.startswith(cn + '::') and not a0 <= a < a0 + n]
            if hit: print(f'WARNING: class {cn} of the public {p} also has symbols outside this run in the relink map ({hit[0][0]:#x} {hit[0][1][:50]}): rename it unless it is the real class')

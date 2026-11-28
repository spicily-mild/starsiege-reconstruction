"""Disassemble public functions of an OMF object (objdump cannot read Borland objects). Fixup targets are named.
usage: .venv/bin/python -I scripts/objdis.py OBJ [SYMBOL-SUBSTRING] [--head N]
  no SYMBOL: one line per public function of _TEXT (offset, size, first instructions): a quick look at a scratch compile.
  --head N: only the first N instructions of each function (default: all when a symbol is given, 3 in the listing)."""
import sys, os
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
try: import capstone                    # plain python3 has no capstone: run this tool again under .venv (2026-11-28)
except ImportError:
    import os as _os, sys as _sys
    _d = _os.path.dirname(_os.path.abspath(__file__)); _v = [p for p in (_d + '/../.venv/bin/python', _d + '/../../.venv/bin/python') if _os.path.exists(p)]
    if not _v or _sys.prefix != _sys.base_prefix: raise
    _os.execv(_v[0], [_v[0]] + (['-I'] if _sys.flags.isolated else []) + _sys.argv)
import calibrate as c, capstone, obj_externs as oe
argv = sys.argv[1:]; head = None
if '--head' in argv: k = argv.index('--head'); head = int(argv[k + 1]); del argv[k:k + 2]
if not argv: sys.exit(__doc__)
obj = argv[0]; want = argv[1] if len(argv) > 1 else None
pubs, segs, fix, names = c.parse_omf(obj)
lens, opubs = oe.layout(obj)
by_off = {(sn, o): n for n, (sn, o) in opubs.items()}
tgt = {}
for seg, off, selfrel, kind, name, add in oe.fixups(obj):
    if seg == '_TEXT': tgt[off] = name if kind == 'ext' else by_off.get((name, add), '%s+%#x' % (name, add) if add else name)
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
for si, sn in names.items():
    if sn != '_TEXT': continue
    lst = sorted((o, n) for n, (s, o) in pubs.items() if s == si)
    for k, (off, nm) in enumerate(lst):
        if want and want not in nm: continue
        end = lst[k + 1][0] if k + 1 < len(lst) else len(segs[si])
        ins = list(md.disasm(bytes(segs[si][off:end]), off))
        if not want:
            print('%6x %5d B  %-60s %s' % (off, end - off, nm[:60], ' | '.join(i.mnemonic + ' ' + i.op_str for i in ins[:head or 3])))
            continue
        print('%s  (%d B)' % (nm, end - off))
        for i in ins[:head]:
            t = [tgt[x] for x in range(i.address, i.address + i.size) if x in tgt]
            print('  %5x  %s %s%s' % (i.address, i.mnemonic, i.op_str, '   ; -> ' + t[0][:70] if t else ''))

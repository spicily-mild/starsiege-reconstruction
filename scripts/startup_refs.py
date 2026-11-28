"""Data/BSS addresses (>= 0x6b4768) touched by the code of the function at f (up to its first ret). Used by delink_retail.py --cut."""
try: import capstone                    # plain python3 has no capstone: run this tool again under .venv (2026-11-28)
except ImportError:
    import os as _os, sys as _sys
    _d = _os.path.dirname(_os.path.abspath(__file__)); _v = [p for p in (_d + '/../.venv/bin/python', _d + '/../../.venv/bin/python') if _os.path.exists(p)]
    if not _v or _sys.prefix != _sys.base_prefix: raise
    _os.execv(_v[0], [_v[0]] + (['-I'] if _sys.flags.isolated else []) + _sys.argv)
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
def refs(pe, f, n=160):
    md = Cs(CS_ARCH_X86, CS_MODE_32); d = []; b = []
    for ins in md.disasm(bytes(pe.read(f, n)), f):
        for tok in ins.op_str.replace('[', ' ').replace(']', ' ').replace(',', ' ').split():
            if tok.startswith('0x'):
                v = int(tok, 16)
                if 0x6b47e4 <= v < 0x71d394: d.append(v)
                elif 0x71d394 <= v < 0x846000: b.append(v)
        if ins.mnemonic == 'ret': break
    return d, b

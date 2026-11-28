#!/usr/bin/env python3
"""Functions of a Borland object for byte searches, whichever compiler wrote it (module; used by the probes compiler_compare.py
and source_check.py).

funcs(obj) -> {mangled name: (bytes, set of wildcard offsets)}: the publics of _TEXT (as tool_compare.functions) and every
  function that has its own virtual segment (COMDEF 0xB0). bcc32 5.3 (C++Builder 3) with our flags puts EVERY function in a
  virtual segment; bcc32 5.2 only inline and template functions. Fixup bytes are wildcards, and so are the operands of calls and
  jumps that leave the function: inside _TEXT they are fixed displacements, in a virtual segment they are fixups, and in another
  build the neighbours lie elsewhere.
same(x, y): two such functions are equal outside either one's wildcards.   found(f, blob): the function occurs in a code blob.
GATE (2026-11-22): blkstrm.cpp, filrstrm.cpp and volstrm.cpp compiled with 5.2 and the release flags: every function with at
least 16 fixed bytes is found in retail 1.000 (16+2, 12+2, 74+7 functions: scripts/probes/compiler_compare.py).
"""
import os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
try: import capstone                    # plain python3 has no capstone: run this tool again under .venv (2026-11-28)
except ImportError:
    import os as _os, sys as _sys
    _d = _os.path.dirname(_os.path.abspath(__file__)); _v = [p for p in (_d + '/../.venv/bin/python', _d + '/../../.venv/bin/python') if _os.path.exists(p)]
    if not _v or _sys.prefix != _sys.base_prefix: raise
    _os.execv(_v[0], [_v[0]] + (['-I'] if _sys.flags.isolated else []) + _sys.argv)
import calibrate as c, tool_compare as tc, omf, capstone
from omf_communal import _idx, _comdef_entries

def funcs(obj):
    """-> {name: (bytes, wildcard offsets)}: the publics of _TEXT (tool_compare.functions) and every function that has its own
    virtual segment (COMDEF 0xB0; bcc32 5.3 with our flags puts EVERY function in one, 5.2 only inline and template functions)."""
    out = {n: (b, m) for n, b, m in tc.functions(obj)}
    d = open(obj, 'rb').read()
    ext = 0; vname = {}; data = {}; mask = {}; last = None
    for t, b in ((r[0], r[1]) for r in omf.records(d)):
        tt = t & 0xFE
        if tt == 0x8C:
            k = 0
            while k < len(b):
                k += 1 + b[k]; _, k = _idx(b, k); ext += 1
        elif t == 0xB0:
            for nm, raw, ti in _comdef_entries(b):
                ext += 1; vname[ext] = nm
        elif tt == 0xA0:
            si, k = _idx(b, 0)
            off = struct.unpack_from('<I' if t & 1 else '<H', b, k)[0]; k += 4 if t & 1 else 2
            last = None
            if si >= 0x4000:
                buf = data.setdefault(si - 0x4000, bytearray())
                if len(buf) < off + len(b) - k: buf.extend(bytes(off + len(b) - k - len(buf)))
                buf[off:off + len(b) - k] = b[k:]; last = (si - 0x4000, off)
        elif tt == 0x9C and last:
            for kind, it in omf.fixupp_items(b, bool(t & 1)):
                if kind == 'fix':
                    w = {0: 1, 1: 2, 2: 2, 3: 4, 4: 2, 5: 2, 9: 4, 11: 6, 13: 4}.get(it[1], 4)
                    mask.setdefault(last[0], set()).update(range(last[1] + it[2], last[1] + it[2] + w))
    for n, buf in data.items():
        nm = vname.get(n, '')
        if re.search(r'\$x?q', nm) and not nm.startswith('@$xt') and nm not in out:
            out[nm] = (bytes(buf), mask.get(n, set()))
    # a call or jump out of the function is a fixup in a virtual segment but a fixed displacement inside _TEXT: wildcard both
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    for nm, (b, m) in list(out.items()):
        m = set(m)
        for ins in md.disasm(b, 0):
            if ins.size == 5 and b[ins.address] in (0xE8, 0xE9):
                tgt = ins.address + 5 + struct.unpack_from('<i', b, ins.address + 1)[0]
                if not (0 <= tgt < len(b)) or any(x in m for x in range(ins.address + 1, ins.address + 5)):
                    m.update(range(ins.address + 1, ins.address + 5))
        out[nm] = (b, m)
    return out

def same(x, y):
    """two (bytes, mask) functions equal outside either one's wildcards"""
    return len(x[0]) == len(y[0]) and all(x[0][i] == y[0][i] for i in range(len(x[0])) if i not in x[1] and i not in y[1])

def found(f, blob):
    b, m = f
    return bool(re.search(b''.join(b'.' if i in m else re.escape(b[i:i + 1]) for i in range(len(b))), blob, re.S))

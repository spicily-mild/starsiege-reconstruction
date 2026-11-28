#!/usr/bin/env python3
"""Stack-width check of declarations (cheap-list multiplier, 2026-11-22; idea from rea's ReaPrototypeConflictProbe: a callee's `RET n`
must agree with the stack bytes its declaration implies). For every retail function the swapped objects call by name, the Borland
mangled name's parameter list gives the stack bytes the caller pushes; the retail callee's `ret N` says how many it pops.

usage (repo root): .venv/bin/python -I scripts/stack_width_check.py [--objs DIR] [--list SWAPS] [--all]
Rules (Borland C++ 5.0x): `$qqr` = __fastcall: `this` (members) and the first integer-sized arguments (int, char, short, long, enum,
bool, pointer, reference) go in EAX, EDX, ECX, up to three in all; float (4), double (8), long double (12) and everything after the
third register argument go on the stack, and the CALLEE pops them (`ret N`). `$q` without `qr` = cdecl: the caller pops (`ret`).
A function is left out when the count is unknowable from the name: a class passed by value, a template argument, a static member
(no `this`: cannot be told from the name), varargs counted as cdecl only. Retail `ret` immediates are read from the callee's extent
(calibrate.retail_sizes()); a callee with returns of different widths is left out.
Output: MISMATCH lines (declared stack bytes != retail ret N), then a summary. A mismatch means the declaration's parameter kinds
are wrong (an int that is a float, a missing or extra stack parameter), or the function is static (no this).
GATE (2026-11-22, one round): current swapped tree (485 objects, 2,888 called names): 2,085 agree, 13 agree as static members
(GFXBitmap::create, Persistent::Base::addField, SimConsoleEvent::post, ...: all exact Tribes callers, so the static reading is right),
0 mismatches, 790 not judged (736 names whose count is unknowable, 39 callees without extent, 15 with returns of two widths).
Planted errors (each agreeing fastcall call with stack parameters, its name changed): 45 of 57 caught: every plant that changes the
stack width (an extra or missing stack parameter, a float declared int while registers are free). LIMIT: blind to changes that keep the
width (a float declared int when the three registers are full: both 4 stack bytes; register-only parameters: the C46 updateEffects
case). Use: when a call site's pushes differ in funcdiff, run this to see whether the callee's declaration is the cause."""
import os, sys, re, glob, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT); sys.path.insert(0, ROOT + '/scripts')
try: import capstone                    # plain python3 has no capstone: run this tool again under .venv (2026-11-28)
except ImportError:
    import os as _os, sys as _sys
    _d = _os.path.dirname(_os.path.abspath(__file__)); _v = [p for p in (_d + '/../.venv/bin/python', _d + '/../../.venv/bin/python') if _os.path.exists(p)]
    if not _v or _sys.prefix != _sys.base_prefix: raise
    _os.execv(_v[0], [_v[0]] + (['-I'] if _sys.flags.isolated else []) + _sys.argv)
import obj_externs, calibrate as c, delink, capstone

PRIM = {'i': 'r', 'ui': 'r', 'c': 'r', 'uc': 'r', 'zc': 'r', 's': 'r', 'us': 'r', 'l': 'r', 'ul': 'r', 'o': 'r', 'b': 'r',
        'f': 4, 'd': 8, 'g': 12, 'v': 0}
def params(sig):
    """list of kinds ('r' register-able, int bytes for stack-only), or None when unknowable; 'e' marks varargs"""
    out = []; k = 0
    while k < len(sig):
        ch = sig[k]
        if ch == 'x' or ch == 'w': k += 1; continue                      # const / volatile
        if ch in 'pr':                                                     # pointer / reference: skip the pointee
            k += 1
            while k < len(sig) and sig[k] in 'xwpr': k += 1
            if k < len(sig) and sig[k].isdigit():
                m = re.match(r'\d+', sig[k:]); k += len(m.group(0)) + int(m.group(0))
            elif k < len(sig) and sig[k] == '%':
                j = sig.index('%', k + 1); k = j + 1
            elif k < len(sig) and sig[k] == 'q':                           # pointer to function: give up
                return None
            else:
                m = re.match(r'(ui|uc|zc|us|ul|[a-z])', sig[k:]); k += len(m.group(0)) if m else 1
            out.append('r'); continue
        if ch == 't' and k + 1 < len(sig) and sig[k + 1].isdigit():         # repeat of parameter n
            n = int(sig[k + 1]); k += 2
            if n - 1 >= len(out): return None
            out.append(out[n - 1]); continue
        if ch == 'e': out.append('e'); k += 1; continue
        if ch.isdigit() or ch == '%': return None                          # class / template by value: size unknown
        m = re.match(r'(ui|uc|zc|us|ul|[a-z])', sig[k:])
        if not m or m.group(0) not in PRIM: return None
        v = PRIM[m.group(0)]; k += len(m.group(0))
        if v != 0: out.append(v)
    return out

def declared(name):
    """(convention, stack bytes) from a Borland mangled name, or None"""
    m = re.match(r'@(.+)\$(q.*)$', name)
    if not m: return None
    path, sig = m.group(1), m.group(2)
    if not sig.startswith('q'): return None
    member = '@' in path and not path.split('@')[-1].startswith('$')            # Class@name (constructors $bctr are members too)
    if path.split('@')[-1] in ('$bctr', '$bdtr'): member = True
    if sig.startswith('qqr'): conv, rest = 'fastcall', sig[3:]
    elif sig.startswith('qqs') or sig.startswith('qqv'): return None
    else: conv, rest = 'cdecl', sig[1:]
    ps = params(rest)
    if ps is None: return None
    if 'e' in ps or conv == 'cdecl': return ('cdecl', 0)
    def width(regs):
        st = 0
        for p in ps:
            if p == 'r' and regs < 3: regs += 1
            elif p == 'r': st += 4
            else: st += p
        return st
    return ('fastcall', width(1 if member else 0), width(0) if member else None)

def main():
    a = sys.argv[1:]; ALL = '--all' in a
    objdir = a[a.index('--objs') + 1] if '--objs' in a else 'work/m4'; lst = a[a.index('--list') + 1] if '--list' in a else 'tools/swaps.txt'
    pe = delink.PE(ROOT + '/data/builds/Starsiege_1000_retail.exe'); exe = c.load_exe(); sizes = c.retail_sizes() or {}
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    seen = {}; stats = collections.Counter(); out = []
    for l in open(lst):
        if not l.strip() or l.lstrip().startswith('#'): continue
        f = l.split(); stem = os.path.basename(f[0]).rsplit('.', 1)[0]
        objs = glob.glob('%s/**/%s.obj' % (objdir, stem), recursive=True) or glob.glob('work/m4/%s.obj' % stem)
        if not objs: continue
        try: found, bad = obj_externs.resolve(max(objs, key=os.path.getmtime), {'_TEXT': int(f[1], 16)}, pe)
        except Exception: continue
        for nm, addrs in found.items():
            if len(addrs) != 1 or not nm.startswith('@'): continue
            ad = next(iter(addrs))
            if (nm, ad) in seen: seen[(nm, ad)].add(stem); continue
            seen[(nm, ad)] = {stem}
    for (nm, ad), stems in sorted(seen.items(), key=lambda x: x[0][1]):
        d = declared(nm)
        if d is None: stats['name: count unknowable'] += 1; continue
        sz = sizes.get(ad)
        if not sz: stats['callee: no extent'] += 1; continue
        rets = set()
        for ins in md.disasm(c.retail_bytes(exe, ad, sz), ad):
            if ins.mnemonic == 'ret': rets.add(int(ins.op_str, 16) if ins.op_str else 0)
        if len(rets) != 1: stats['callee: no single ret width'] += 1; continue
        r = rets.pop(); want = d[1]
        if r == want: stats['agree'] += 1; ALL and print('agree     %#x %s (%s %d)' % (ad, nm, d[0], want)); continue
        if len(d) > 2 and d[2] is not None and r == d[2]:
            stats['agree as a static member'] += 1; ALL and print('static    %#x %s' % (ad, nm)); continue
        stats['MISMATCH'] += 1
        out.append('MISMATCH  %#x %s: declared %s, %d stack bytes; retail ret %d (called from %s)' % (ad, nm, d[0], want, r, ', '.join(sorted(stems))))
    for x in out: print(x)
    print('stack_width_check: %d called names; %s' % (len(seen), ', '.join('%s %d' % kv for kv in sorted(stats.items()))))

if __name__ == '__main__': main()

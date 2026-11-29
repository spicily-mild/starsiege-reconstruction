#!/usr/bin/env python3
"""Which header-inline forms does bcc32 5.02 emit as an out-of-line copy when NOTHING in the file calls them? (W-054, the helper sets)

Retail opens 114+ game files with the same block of out-of-line inline helpers that nothing calls, and 9 files with one lone copy of
helper A (`p ? p->+0x154 : 0`, a float). This probe compiles small files (variants x flag sets) the way Dynamix did (calibrate.compile_at)
and prints, per case, the code symbols the object holds. A case that shows an unreferenced copy is the 1999 form we are looking for.
usage (repo root): .venv/bin/python -I scripts/probes/inline_emit.py [--keep] [VARIANT ...]
CAUTION: objdis --head 0 lists PUBLIC symbols only; a static function shows only as the next symbol's offset (18 = 24 B before it).
Score (2026-11-28, first round, against retail 0x40da84): every inline form (in class, out of class, virtual, static inline, in an
anonymous namespace, with a loop) under base, -vi-, -v, -Vs, no -V, -V0 and -Od: nothing emitted unreferenced (with -vi-/-v a USED one
becomes a communal: one copy per link, not retail's 114). Emitted unreferenced: a plain static function and NON-inline out-of-class
members in an anonymous namespace; anon_ns_member and static_member_arg give retail's exact 24 bytes (8b1085d27407d982540100 00c3d905...).
"""
import os, re, subprocess, sys, shutil
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); sys.path.insert(0, ROOT + '/scripts')
import calibrate as c
W = ROOT + '/work/inline_emit'
OBJ = 'struct Obj { char pad[0x154]; float v; };\n'
VARIANTS = {
 'inclass_2ret':   'struct P { Obj *p; float value() { if (p) return p->v; return 0.0f; } };\n',
 'inclass_cond':   'struct P { Obj *p; float value() { return p ? p->v : 0.0f; } };\n',
 'outofclass_inl': 'struct P { Obj *p; float value(); };\ninline float P::value() { if (p) return p->v; return 0.0f; }\n',
 'virtual_inl':    'struct P { Obj *p; virtual float value() { if (p) return p->v; return 0.0f; } };\n',
 'static_inl':     'static inline float pval(Obj *p) { if (p) return p->v; return 0.0f; }\n',
 'loop_inl':       'struct P { Obj *p; float value() { float s = 0; for (int i = 0; i < 3; i++) if (p) s += p->v; return s; } };\n',
 'ctor_inl':       'struct P { Obj *p; P() { p = 0; } float value() { if (p) return p->v; return 0.0f; } };\n',
 'static_plain':   'static float pval(Obj *p) { if (p) return p->v; return 0.0f; }\n',
 'anon_ns':        'namespace { float pval(Obj *p) { if (p) return p->v; return 0.0f; } }\n',
 'anon_ns_member': 'namespace { struct P { Obj *p; float value(); }; float P::value() { if (p) return p->v; return 0.0f; } }\n',
 'local_class':    'static int f() { struct L { Obj *p; float value() { if (p) return p->v; return 0.0f; } }; return 0; }\n',
 'anon_inclass':   'namespace { struct P { Obj *p; float value() { if (p) return p->v; return 0.0f; } }; }\n',
 'anon_ctor':      'namespace { struct R { int t; bool started; R(); }; R::R() { started = false; } }\n',
 'static_member_arg': 'struct P { Obj *p; };\nstatic float pval(P *q) { if (q->p) return q->p->v; return 0.0f; }\n',
 'used_once':      'struct P { Obj *p; float value() { if (p) return p->v; return 0.0f; } };\nfloat use(P *q) { return q->value(); }\n',
}
TAIL = 'int other(int a) { return a + 1; }\n'
FLAGS = {'base': c.BASE, '-vi-': c.BASE + ' -vi-', '-v': c.BASE + ' -v', '-Vs': c.BASE.replace(' -V ', ' -Vs '),
         'noV': c.BASE.replace(' -V ', ' '), '-V0': c.BASE.replace(' -V ', ' -V0 '), '-Od': c.BASE.replace('-O2', '-Od')}

def syms(obj):
    out = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/objdis.py', obj, '--head', '0'], capture_output=True, text=True).stdout
    return [l.strip() for l in out.splitlines() if l.strip()]

def main():
    os.makedirs(W + '/code', exist_ok=True)
    print('%-16s %-6s %s' % ('variant', 'flags', 'symbols in the object (objdis --head 0)'))
    only = [a for a in sys.argv[1:] if not a.startswith('--')]
    for vn, body in VARIANTS.items():
        if only and vn not in only: continue
        src = '%s/code/ie_%s.cpp' % (W, vn); open(src, 'w').write(OBJ + body + TAIL)
        for fn, fl in FLAGS.items():
            o = c.compile_at(src, W + '/obj_' + fn.strip('-'), fl)
            s = syms(o) if o else ['COMPILE-ERROR']
            names = [x for x in s if re.search(r'value|pval|other|use|@P@', x)] or s[:6]
            print('%-16s %-6s %s' % (vn, fn, ' | '.join(names)[:150]))
    if '--keep' not in sys.argv: shutil.rmtree(W, ignore_errors=True)

if __name__ == '__main__': main()

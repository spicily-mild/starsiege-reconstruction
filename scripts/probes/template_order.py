"""Probe: in what order does BCC32 5.02 emit template member-function instances (communals) in a TU?
Generates small TUs that use Vector<A>, Vector<B>, Vector<C>, Vector<D*> in different ways (member declaration order, constructor order,
first use in an earlier function, class completion through a base, a by-value member of an earlier struct), compiles each with the
project flags and prints the emitted order of the ~Vector instances. Context: simInteriorShape (PROGRESS_LOG fifteenth (9), sixteenth).
usage: .venv/bin/python -I scripts/probes/template_order.py"""
import os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c, subprocess
OUT = ROOT + '/work/probe/tord'
HDR = r'''
#include <tvector.h>
struct A { int a; }; struct B { int b; }; struct C { int c; }; struct D;
'''
CASES = {
 'members ABC D*': 'struct S { Vector<A> a; Vector<B> b; Vector<C> c; Vector<D*> d; S(); ~S(); }; S::S(){} S::~S(){}',
 'members, D* used in an earlier fn': 'struct S { Vector<A> a; Vector<B> b; Vector<C> c; Vector<D*> d; S(); ~S(); void f(); };\n'
     'void S::f(){ d.setSize(3); } S::S(){} S::~S(){}',
 'D* member of earlier struct, inline ctor': 'struct T { Vector<D*> d; T(){} };\nstruct S { Vector<A> a; Vector<B> b; Vector<C> c; T t; S(); ~S(); }; S::S(){} S::~S(){}',
 'D* via a derived class (class completion)': 'struct L : public Vector<D*> { void g(); };\nstruct S { Vector<A> a; Vector<B> b; Vector<C> c; Vector<D*> d; S(); ~S(); }; S::S(){} S::~S(){}',
 'typedef only': 'typedef Vector<D*> DL;\nstruct S { Vector<A> a; Vector<B> b; Vector<C> c; DL d; S(); ~S(); }; S::S(){} S::~S(){}',
 'pointer member to Vector<D*> first': 'struct S { Vector<D*>* pd; Vector<A> a; Vector<B> b; Vector<C> c; Vector<D*> d; S(); ~S(); }; S::S(){} S::~S(){}',
 'sizeof(Vector<D*>) early': 'enum { K = sizeof(Vector<D*>) };\nstruct S { Vector<A> a; Vector<B> b; Vector<C> c; Vector<D*> d; S(); ~S(); }; S::S(){} S::~S(){}',
 'dtor before ctor in file': 'struct S { Vector<A> a; Vector<B> b; Vector<C> c; Vector<D*> d; S(); ~S(); }; S::~S(){} S::S(){}',
}
import omf, omf_communal as oc
def order(obj):
    d = open(obj, 'rb').read(); ext = 0; virt = {}; seen = []
    for t, b, _ in omf.records(d):
        if t == 0x8C:
            k = 0
            while k < len(b): n = b[k]; k += 1 + n; _, k = oc._idx(b, k); ext += 1
        elif t == 0xB0:
            for nm, raw, ti in oc._comdef_entries(b): ext += 1; virt[ext] = nm
        elif t in (0xA0, 0xA1):
            i, _ = oc._idx(b, 0); nm = virt.get(i - 0x4000, '')
            if '$bdtr' in nm and '%Vector$' in nm:
                k = nm.split('%Vector$t')[1].split('%')[0]
                if k not in seen: seen.append(k)
    return seen
for i, (name, body) in enumerate(CASES.items()):
    src = '%s/code/t%d.cpp' % (OUT, i)
    open(src, 'w').write(HDR + body + '\n')
    obj = c.compile_at(src, OUT, c.SETS['base'] if hasattr(c, 'SETS') else c.BASE)
    print('%-44s %s' % (name, ' '.join(order(obj)) if obj else 'COMPILE FAILED: ' + open('%s/t%d.log' % (OUT, i)).read()[-300:]))

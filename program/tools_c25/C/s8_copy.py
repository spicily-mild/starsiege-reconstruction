"""S8: named local copy of a parameter. Prints prologue+first uses (objdis) per variant to see whether the copy gets its own register,
shares the parameter's, or lives in a frame slot."""
import sys; sys.path.insert(0, '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/C')
from c25lib import *
H = 'struct E { int type; int a, b, c, d; }; struct B { int f; int g(const E*); }; extern void g1(int); extern int h(int);\n'
V = {}
V['plain'] = 'int __fastcall plain(const E *e) { g1(e->a); g1(e->b); g1(e->c); g1(e->d); g1(e->a); g1(e->b); return e->type; }'
V['copy'] = 'int __fastcall copy(const E *e) { const E *c = e; g1(c->a); g1(c->b); g1(c->c); g1(c->d); g1(c->a); g1(c->b); return c->type; }'
V['copyBoth'] = 'int __fastcall copyBoth(const E *e) { const E *c = e; g1(c->a); g1(c->b); g1(e->c); g1(c->d); g1(e->a); g1(c->b); return c->type; }'
V['copyCase'] = 'int __fastcall copyCase(const E *e) { switch (e->type) { case 1: { const E *c = e; g1(c->a); g1(c->b); g1(c->c); g1(c->d); break; } case 2: g1(e->a); break; } return e->b; }'
V['copyCaseMany'] = 'int __fastcall copyCaseMany(const E *e, int n) { int s = 0; switch (e->type) { case 1: { const E *c = e; g1(c->a); g1(c->b); g1(c->c); g1(c->d); for (int i = 0; i < n; i++) s += c->a + i; break; } case 2: g1(e->a); break; } return s + e->b; }'
V['castCopy'] = 'int __fastcall castCopy(const void *e) { const E *c = (const E*)e; g1(c->a); g1(c->b); g1(c->c); g1(c->d); g1(c->a); g1(c->b); return c->type; }'
V['castUse'] = 'int __fastcall castUse(const void *e) { g1(((const E*)e)->a); g1(((const E*)e)->b); g1(((const E*)e)->c); g1(((const E*)e)->d); g1(((const E*)e)->a); g1(((const E*)e)->b); return ((const E*)e)->type; }'
V['copyHeavy'] = 'int __fastcall copyHeavy(const E *e, int n) { const E *c = e; int s = 0; for (int i = 0; i < n; i++) s += c->a + i + e->b; return s; }'
V['copyMod'] = 'int __fastcall copyMod(const E *e, int n) { const E *c = e; int s = 0; for (int i = 0; i < n; i++) { s += c->a; c = (const E*)c->b; } return s + e->a; }'
out, log = build('s8', V, H)
print(log[-400:] if 'Error' in log else '')
for k in V:
    print('==', k); print('\n'.join(out[k].splitlines()[:16]))

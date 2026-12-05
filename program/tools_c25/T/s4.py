LAST = 'exty = bma->get()->getBitmap(13)->getHeight();'
H = 'int v = a1; for (int i = 0; i < 100; i++) g(v); '
FUNCS = [('base', H+LAST), ('voidc', H+LAST+'(void)v;'), ('ifz', H+LAST+'if (0) g(v);'), ('selfa', H+LAST+'v = v;'),
 ('after', H+LAST+'exty2 = v;'), ('afterif', H+LAST+'if (tag) g(v);'),
 ('twoafter', 'int v = a1, w = a2; for (int i = 0; i < 100; i++) g(v+w); '+LAST+'exty2 = v + w;'),
 ('threeafter', 'int v = a1, w = a2, z = a3; for (int i = 0; i < 100; i++) g(v+w+z); '+LAST+'exty2 = v + w + z;'),
 ('fourafter', 'int v = a1, w = a2, z = a3, y = a4; for (int i = 0; i < 100; i++) g(v+w+z+y); '+LAST+'exty2 = v + w + z + y;'),
]

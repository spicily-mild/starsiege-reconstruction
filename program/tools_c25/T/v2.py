O = '            extent.y = tabBma->getBitmap(13)->getHeight();'
def r(s): return [(O, '            ' + s)]
RES = '      ResourceManager *res = SimResource::get(manager);'
V = [('base', []),
 ('named_b', r('GFXBitmap *b = tabBma->getBitmap(13); extent.y = b->getHeight();')),
 ('named_h', r('int hh = tabBma->getBitmap(13)->getHeight(); extent.y = hh;')),
 ('named_a', r('GFXBitmapArray *a = tabBma; extent.y = a->getBitmap(13)->getHeight();')),
 ('named_arr_b', r('GFXBitmapArray *a = tabBma; GFXBitmap *b = a->getBitmap(13); extent.y = b->getHeight();')),
 ('b_decl_top', [(RES, '      GFXBitmap *b; ' + RES.strip()), (O, '            b = tabBma->getBitmap(13); extent.y = b->getHeight();')]),
]

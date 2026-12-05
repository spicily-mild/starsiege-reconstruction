O = '            extent.y = tabBma->getBitmap(13)->getHeight();'
def r(s): return [(O, '            ' + s)]
V = [('ref', r('GFXBitmap &b = *tabBma->getBitmap(13); extent.y = b.getHeight();')),
 ('constp', r('const GFXBitmap *b = tabBma->getBitmap(13); extent.y = b->getHeight();')),
 ('b_then_h', r('GFXBitmap *b = tabBma->getBitmap(13); int hh = b->getHeight(); extent.y = hh;')),
 ('twice', r('GFXBitmap *b = tabBma->getBitmap(13); extent.y = b->getHeight(); extent.y = b->getHeight();')),
 ('ctemp', r('extent.y = (tabBma->getBitmap(13), tabBma->getBitmap(13))->getHeight();')),
 ('deref_op', r('extent.y = (*tabBma)[13]->getHeight();')),
 ('ptrfield', r('extent.y = tabBma->getBitmap(13)->size.y;')),
]

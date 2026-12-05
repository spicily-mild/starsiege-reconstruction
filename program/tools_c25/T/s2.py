FUNCS = [
 ('a', 'exty = bma->get()->getBitmap(13)->getHeight();'),
 ('b', 'exty = bma->get()->getBitmap(13)->h;'),
 ('c', 'Bm *b = bma->get()->getBitmap(13); exty = b->getHeight();'),
 ('d', 'exty = mk(13)->getHeight();'),
 ('e', 'exty = mk(13)->h;'),
 ('f', 'exty = bma->get()->getBitmap(13)->getHeight(); exty2 = bma->get()->getBitmap(12)->getHeight();'),
 ('g', 'exty = bma->get()->getBitmap(tag)->getHeight();'),
]

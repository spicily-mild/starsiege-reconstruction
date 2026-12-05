LOOP = 'for (int i = 0; i < bma->get()->getCount(); i++) bma->get()->getBitmap(i)->attribute |= 1;'
LAST = 'exty = bma->get()->getBitmap(13)->getHeight();'
FUNCS = [
 ('base', 'Res *r = manager->load(nm(manager, tag), true); bma = r; if (r) { %s %s }' % (LOOP, LAST)),
 ('noloop', 'Res *r = manager->load(nm(manager, tag), true); bma = r; if (r) { %s }' % LAST),
 ('lastonly', LAST),
 ('loopfirst', '%s %s' % (LOOP, LAST)),
 ('twice', 'bma = manager->load(nm(manager, tag), true); %s %s exty2 = bma->get()->getBitmap(12)->getHeight();' % (LOOP, LAST)),
]

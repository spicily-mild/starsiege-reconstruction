O = '            extent.y = tabBma->getBitmap(13)->getHeight();'
def r(s): return [(O, '            ' + s)]
L = 'extent.y = tabBma->getBitmap(13)->getHeight();'
V = [('after_tag', r(L + ' extent.x = tag;')),
 ('after_name', r(L + ' extent.x = (int)name;')),
 ('after_res', r(L + ' extent.x = (int)res;')),
 ('after_i', r('int j = 0; ' + L + ' extent.x = j;')),
 ('before_tag', r('extent.x = tag; ' + L)),
 ('both', r('extent.x = tag; ' + L + ' extent.x = tag;')),
]

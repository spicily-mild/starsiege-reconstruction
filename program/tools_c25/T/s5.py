LAST = 'exty = bma->get()->getBitmap(13)->getHeight();'
def mk(n, k=2):
    vs = ['a%d' % (j+1) for j in range(n)]
    s = ''.join('int v%d = %s; ' % (j, vs[j]) for j in range(n))
    s += 'for (int i = 0; i < 100; i++) g(%s); ' % ('+'.join('v%d' % j for j in range(n)) or '0')
    return s + LAST + ('exty2 = %s;' % '+'.join('v%d' % j for j in range(n)) if n else '')
FUNCS = [('L%d' % n, mk(n)) for n in range(0, 6)]

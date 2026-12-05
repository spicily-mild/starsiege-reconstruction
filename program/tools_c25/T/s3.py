LAST = 'exty = bma->get()->getBitmap(13)->getHeight();'
def loopvars(n, k):  # n loop-carried locals, each used k times in a loop
    s = ''.join('int v%d = a%d; ' % (j, j % 6 + 1) for j in range(n))
    s += 'for (int i = 0; i < 100; i++) { ' + ''.join('g(v%d); ' % j for j in range(n) for _ in range(k)) + '} '
    return s
FUNCS = [('n0', loopvars(0,1)+LAST), ('n2', loopvars(2,2)+LAST), ('n3', loopvars(3,2)+LAST), ('n4', loopvars(4,2)+LAST), ('n6', loopvars(6,3)+LAST), ('n10', loopvars(10,3)+LAST)]

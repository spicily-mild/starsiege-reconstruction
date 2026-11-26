import sys
f, old, new, mode = sys.argv[1:5]
s = open(f).read(); o = open(old).read().rstrip('\n'); n = open(new).read().rstrip('\n')
if mode == 'apply':
    assert s.count(o) == 1, 'old text not unique'
    open(f, 'w').write(s.replace(o, n))
else:
    open(f, 'w').write(s.replace(n, o))

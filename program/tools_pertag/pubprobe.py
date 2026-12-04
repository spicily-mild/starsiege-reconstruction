import sys, runpy
sys.path.insert(0, 'scripts'); import omf_communal
N = '@$xt$16SimGui@ArrayCtrl'; done = []
orig = omf_communal.drop_communals
def w_(data, names):
    if not done:
        done.append(1); g = sys._getframe(1).f_globals
        print('PUB', hex(g['publics'].get(N, 0)))
        for w in g['swaps']:
            tags = [k for k in ('defines', 'kept', 'newpub', 'outside') if N in w.get(k, ())]
            if tags: print('SWAPW', w['obj'].split('/')[-1], hex(w['tlo']), hex(w['thi']), tags)
    return orig(data, names)
omf_communal.drop_communals = w_
sys.argv = ['scripts/delink_retail.py', '--swaps', 'work/m4/all.swaps', '--no-link']
runpy.run_path('scripts/delink_retail.py', run_name='__main__')

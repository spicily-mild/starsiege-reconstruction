import sys, runpy, os
sys.path.insert(0, 'scripts'); import omf_communal
orig = omf_communal.drop_communals
def w(data, names):
    hit = sorted(n for n in names if 'ArrayCtrl' in n or 'ProfilePack' in n or 'Category' in n)
    if hit: print('DROPPROBE', len(names), hit)
    return orig(data, names)
omf_communal.drop_communals = w
sys.argv = ['scripts/delink_retail.py', '--swaps', 'work/m4/all.swaps', '--no-link']
runpy.run_path('scripts/delink_retail.py', run_name='__main__')

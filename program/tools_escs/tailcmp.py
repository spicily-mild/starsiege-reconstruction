"""Compare the compiler-made tail of work/escs/esCSDelegate.obj (static constructor/destructor, Vector instances, create function, inline virtuals)
with retail 0x460630... masked at the compiled fixups. usage: .venv/bin/python -I recon/program/tools_escs/tailcmp.py"""
import sys, os
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c
pubs, segs, fix, names = c.parse_omf(ROOT + '/work/escs/esCSDelegate.obj')
exe = c.load_exe()
for si, sn in names.items():
    if sn != '_TEXT': continue
    off = [o for n, (s, o) in pubs.items() if s == si and n == '@ESCSDelegate@$bdtr$qqrv'][0]
    tail = bytes(segs[si][off + 76:])
    mask = {x - (off + 76) for x in fix[si] if x >= off + 76}
    ret = c.retail_bytes(exe, 0x460630, len(tail))
    m = set()
    for x in mask:
        for k in range(4): m.add(x + k)
    ok = sum(1 for i in range(len(tail)) if i in m or tail[i] == ret[i])
    print('compiled tail %d B (retail 0x460630..0x%x), equal bytes outside fixups: %d of %d' % (len(tail), 0x460630 + len(tail), ok, len(tail)))
    # per 16 B row mismatches
    bad = [i for i in range(len(tail)) if i not in m and tail[i] != ret[i]]
    print('first differing offsets (retail address):', ['%x' % (0x460630 + i) for i in bad[:12]])

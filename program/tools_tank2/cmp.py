"""tank2 helper: compare the _TEXT of work/<agent>/NAME.obj with retail at ADDR (fixup bytes as wildcards); prints the number of differing bytes.
usage (repo root): .venv/bin/python -I recon/program/tools_tank2/cmp.py NAME 0xADDR   (SS_WORK-style folder work/tank2)"""
import sys
sys.path.insert(0, 'scripts')
import calibrate as c
name, addr = sys.argv[1], int(sys.argv[2], 16)
pubs, segs, fix, names = c.parse_omf('work/tank2/%s.obj' % name)
for si, sn in names.items():
    if sn == '_TEXT':
        b = bytes(segs[si]); m = fix.get(si, set())
        r = c.retail_bytes(c.load_exe(), addr, len(b))
        d = [i for i in range(len(b)) if i not in m and b[i] != r[i]]
        print('%s _TEXT %d B at %x: %d differing bytes%s' % (name, len(b), addr, len(d), '' if not d else ' first at +%#x' % d[0]))

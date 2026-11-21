"""sshape2 helper: map Inspect description ids (hex, as in the retail calls) to the 1999 script names.
usage: python3 -I idnames.py 0x61aac 0xf6951 ... ; reads data/extract/pick_nov13/data1_files/scripts/*.cs (lines `IDxxx = 00400044, "text";`)."""
import sys, re, glob, os
root = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
m = {}
for f in glob.glob(root + '/data/extract/pick_nov13/data1_files/scripts/*.cs'):
    for l in open(f, errors='replace'):
        r = re.match(r'\s*(ID\w+)\s*=\s*(\d+)\s*,\s*"(.*)"', l)
        if r: m.setdefault(int(r.group(2).lstrip('0') or '0'), []).append((r.group(1), r.group(3)))
for a in sys.argv[1:]:
    v = int(a, 16)
    print('%#x %d %s' % (v, v, m.get(v)))

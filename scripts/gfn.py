"""Print Ghidra-exported functions by address or name substring: gfn.py <dir> <0xADDR|name> ..."""
import sys, glob, re
d = sys.argv[1]; keys = sys.argv[2:]
for fn in sorted(glob.glob(d + '/ss_*.c')):
    txt = open(fn, encoding='utf-8', errors='replace').read()
    for blk in txt.split('\n// ==== ')[1:]:
        head = blk.split('\n', 1)[0]
        for k in keys:
            if (k.startswith('0x') and ('@ ' + k.upper().replace('0X', '0x')) in head) or (not k.startswith('0x') and k in head):
                print('// ==== ' + blk.rstrip()); print()

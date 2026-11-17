"""Find compiled objects whose _TEXT and _DATA appear whole in retail (fixup bytes as wildcards): candidates for --swap.

usage: .venv/bin/python scripts/find_whole.py OBJDIR [NAME]    -> one line per object (NAME: only that one): name, segment sizes, retail hits (unique hit = placement)
Communals (inline functions, vtables) are not checked here; the swap relink checks them."""
import sys, os, re, glob
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c
d, secs = c.load_exe(); reg = {b: (sz, rp) for b, sz, rp in secs}
text = d[reg[0x401000][1]:reg[0x401000][1] + reg[0x401000][0]]
dat = d[reg[0x6b4000][1]:reg[0x6b4000][1] + reg[0x6b4000][0]]
for obj in sorted(glob.glob(sys.argv[1] + '/' + (sys.argv[2] if len(sys.argv) > 2 else '*') + '.obj')):
    pubs, segs, fix, names = c.parse_omf(obj)
    res = {}
    for si, sn in names.items():
        if sn not in ('_TEXT', '_DATA'): continue
        b = bytes(segs.get(si, b''))
        if not b: res[sn] = '-'; continue
        m = fix.get(si, set())
        pat = b''.join(b'.' if i in m else re.escape(b[i:i + 1]) for i in range(len(b)))
        blob, base = (text, 0x401000) if sn == '_TEXT' else (dat, 0x6b4000)
        h = [base + x.start() for x in re.finditer(b'(?=' + pat + b')', blob, re.S)]
        res[sn] = '%x' % h[0] if len(h) == 1 else ('NO' if not h else 'x%d' % len(h))
    ok = res.get('_TEXT', 'NO') not in ('NO',) and not res['_TEXT'].startswith('x') and res.get('_DATA', '-') not in ('NO',) and not res.get('_DATA', '-').startswith('x')
    print('%-6s %-24s _TEXT %-8s _DATA %s' % ('WHOLE' if ok else '', os.path.basename(obj)[:-4], res.get('_TEXT'), res.get('_DATA', '-')))

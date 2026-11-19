"""Retail vtable of a class, slot by slot, beside its first base class (or any other class): which slots the class overrides,
with the retail name (tables/function_names_retail.csv) and the function's size. Decides which virtuals a 1999 class has.
usage: python3 -I scripts/class_vtable.py CLASS [OTHER_CLASS]
  CLASS / OTHER_CLASS as in tables/rtti_classes_retail.csv (e.g. SimLight, OpenGL::Surface). Without OTHER_CLASS the first base
  of CLASS is used. Only the first vtable of each class is listed. `=` marks a slot inherited unchanged from the other class.
  Names are carried guesses unless verified; a slot address inside another listed function means the function list is wrong
  there (simLight: inspectRead at 0x5a9640 was missing). Fifteenth session (2026-11-19)."""
import csv, os, struct, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0, ROOT + '/scripts')
import calibrate as c
args = [a for a in sys.argv[1:] if not a.startswith('--')]
if not args: sys.exit(__doc__)
rows = {r['name']: r for r in csv.DictReader(open(ROOT + '/tables/rtti_classes_retail.csv'))}
def vt(cls):
    r = rows.get(cls)
    if not r or not r['vtables']: sys.exit('no RTTI row with a vtable for %s' % cls)
    v = r['vtables'].split()[0]; a, n = int(v.split('(')[0], 16), int(v.split('(')[1].rstrip(')'))
    return r, a, n
r, a, n = vt(args[0])
other = args[1] if len(args) > 1 else (r['bases'].split('@')[0] if r['bases'] else None)
exe = c.load_exe()
names = {}; sizes = {}
for f in csv.reader(open(ROOT + '/tables/function_names_retail.csv')):
    if f and f[0].startswith('0x'):
        names[int(f[0], 16)] = f[2]; sizes[int(f[0], 16)] = int(f[1] or 0)
starts = sorted(names)
import bisect
def desc(x):
    if x in names: return '%-40s %5d B' % (names[x][:40] or '?', sizes[x])
    k = bisect.bisect_right(starts, x) - 1
    if k >= 0 and x < starts[k] + sizes[starts[k]]: return '(inside %#x %s: function list wrong here)' % (starts[k], names[starts[k]][:24])
    return '(not in the function list)'
slots = struct.unpack('<%dI' % n, c.retail_bytes(exe, a, 4 * n))
oslots = ()
if other:
    _, oa, on = vt(other); oslots = struct.unpack('<%dI' % on, c.retail_bytes(exe, oa, 4 * on))
print('%s: %s B, vtable %#x, %d slots; compared with %s (%d slots)' % (args[0], r['size'], a, n, other, len(oslots)))
for k, x in enumerate(slots):
    same = k < len(oslots) and oslots[k] == x
    print('%3d  %#08x %s %s' % (k, x, '=' if same else ' ', desc(x)))

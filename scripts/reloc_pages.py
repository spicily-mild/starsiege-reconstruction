"""Per-page .reloc order check: is the relinked exe's .reloc order on each page the same as retail's?

usage: .venv/bin/python scripts/reloc_pages.py [EXE=work/retail_relink/xrBStarsiege.exe]     (after a check_state --full / --m4 relink)
Pages are classed by how much of them the recon files of tools/swaps.txt cover (objects in work/m4/). Finding (2026-11-17): every page
fully inside recon files has retail's order exactly (17 of 17), while fully delinked pages mostly do not: ILINK32 orders a page's
entries from the objects' fixup records (grouped by fixup target, see docs/DELINK.md), so the real compiler objects give retail's order
and the order difference is a property of the delinked stand-ins. A fully covered page that differs points at a recon file whose
fixup targets or fixup order differ from the 1999 object even though its bytes match."""
import sys, os, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
M4R = os.environ.get('SS_WORK', 'work/m4').rstrip('/'); M4 = os.path.join(ROOT, M4R)   # per-agent work folder (HARNESS: parallel agents)
RRR = os.environ.get('SS_RELINK', 'work/retail_relink').rstrip('/')   # relink output folder (per agent when SS_WORK is set)
sys.path.insert(0, ROOT + '/scripts')
import delink, calibrate as c

def pages(p):
    pe = delink.PE(p); d = collections.defaultdict(list)
    for a in sorted(pe.reloc_order, key=pe.reloc_order.get): d[a & ~0xfff].append(a)
    return d

R = pages(c.EXE); N = pages(sys.argv[1] if len(sys.argv) > 1 else ROOT + '/work/retail_relink/xrBStarsiege.exe')
rng = []
for l in open(ROOT + '/tools/swaps.txt'):
    if l.startswith('#') or not l.strip(): continue
    # KEY=HEX tokens (e.g. _BSS=75d9c0) are not a _DATA address
    p = [x for x in l.split('#')[0].split() if '=' not in x]; n = os.path.basename(p[0]).rsplit('.', 1)[0]; obj = M4 + '/%s.obj' % n
    if not os.path.exists(obj): continue
    pubs, segs, fix, names = c.parse_omf(obj)
    for si, sn in names.items():
        if sn == '_TEXT': rng.append((int(p[1], 16), int(p[1], 16) + len(segs[si]), n))
        if sn == '_DATA' and len(p) > 2: rng.append((int(p[2], 16), int(p[2], 16) + len(segs[si]), n))
cov = lambda pg: sum(max(0, min(b, pg + 0x1000) - max(a, pg)) for a, b, n in rng) / 0x1000
cls = collections.defaultdict(list)
for p in R: cls['full' if cov(p) >= 0.999 else 'part' if cov(p) > 0 else 'none'].append(p)
for k, nm in (('full', 'pages fully inside recon files'), ('part', 'pages partly inside'), ('none', 'pages without recon code')):
    s = cls[k]; print('%-32s %4d, same order as retail: %d' % (nm, len(s), sum(R[p] == N.get(p) for p in s)))
for p in cls['full']:
    if R[p] != N.get(p): print('  DIFFERS %x: %s' % (p, sorted({n for a, b, n in rng if a < p + 0x1000 and b > p})))
print('all pages: %d of %d in retail order' % (sum(R[p] == N.get(p) for p in R), len(R)))

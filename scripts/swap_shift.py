"""After a failed integration relink: which swapped file is the first to land at a different address than in retail?
Complements anchor_shift.py (delinked anchors): it reads the swapped objects from the relink log and their linked addresses from
the map, and prints the first few swaps in address order with their shift. The culprit is usually the swap just BEFORE the first
shifted one (it grew, e.g. by communals it defines first) or the first shifted one itself.

usage: python3 -I scripts/swap_shift.py [RELINK_LOG=work/m4/all.log] [MAP=work/retail_relink/x.map] [-n 5]"""
import os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
M4R = os.environ.get('SS_WORK', 'work/m4').rstrip('/'); M4 = os.path.join(ROOT, M4R)   # per-agent work folder (HARNESS: parallel agents)
RRR = os.environ.get('SS_RELINK', 'work/retail_relink').rstrip('/')   # relink output folder (per agent when SS_WORK is set)
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c
args = [a for k, a in enumerate(sys.argv[1:], 1) if not a.startswith('-') and sys.argv[k - 1] != '-n']
N = int(sys.argv[sys.argv.index('-n') + 1]) if '-n' in sys.argv else 5
log = open(args[0] if args else M4 + '/all.log', errors='replace').read()
mp = open(args[1] if len(args) > 1 else ROOT + '/work/retail_relink/x.map', errors='replace').read()
addr = {}
for m in re.finditer(r'^\s*0001:([0-9A-F]{8})\s+(\S.*?)\s*$', mp, re.M): addr.setdefault(m.group(2), 0x401000 + int(m.group(1), 16))
def demangle(k):                                                         # enough of Borland's scheme to find the name in the map
    if not k.startswith('@'): return k
    q = k[1:].split('$')[0].split('@'); sp = k.split('$')[1] if '$' in k else ''
    if q[-1] == '' and len(q) > 1: return '::'.join(q[:-1]) + '::' + ('~' if sp == 'bdtr' else '') + q[-2]
    return '::'.join(q)
rows = sorted((int(m.group(2), 16), m.group(1)) for m in re.finditer(r'^SWAP (\S+?)(?:\.obj)?: text \[(0x[0-9a-f]+)', log, re.M))
prev = None; shown = 0
for t, n in rows:
    obj = os.path.join(os.path.dirname(args[0]) if args else M4, n + '.obj')
    if not os.path.exists(obj): continue
    pubs = c.parse_omf(obj)[0]
    # every public votes for the object's linked base (map names are demangled and overloads share a prefix, so one name can match
    # several entries); the most common base wins
    from collections import Counter
    votes = Counter()
    for k, (si, o) in pubs.items():
        nm = demangle(k)
        for key, a in addr.items():
            if key == nm or key.startswith(nm + '('): votes[a - o] += 1
    if not votes: continue
    got = votes.most_common(1)[0][0]
    if got != t:
        if shown == 0: print('last swap at its retail address: %s' % (prev or '-'))
        print('%-24s retail %#x linked %#x (%+d)' % (n, t, got, got - t)); shown += 1
        if shown >= N: break
    else: prev = '%s %#x' % (n, t)
if shown == 0: print('every swapped file is at its retail address')

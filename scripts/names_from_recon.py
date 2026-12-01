"""Harvest guessed function names from recon files into tables/function_names_recon.csv (rule: every guessed name is recorded).
For each NAME (a recon file stem, as for port_file.py) run `port_file.py NAME --all`, take every function row that has a retail
address, demangle the Borland symbol (constructors, destructors, operator=) and append a row (addr, name, confidence, evidence)
when the address is not in the table yet. Placeholder names (slot numbers, unkNN, sub_ADDR) are skipped and counted.
usage (repo root): .venv/bin/python -I scripts/names_from_recon.py [--conf N] [--dry] [--score] NAME...
  --conf N   confidence for exact functions (default 30; functions that are not exact get N-10)
  --dry      print the rows, write nothing
  --score    do not write: compare the harvested names with the rows the table already has for these addresses
  --audit    do not write: for every function port_file did not pair EXACT, compare port_file's address with the `// 0xADDR`
             comment above its definition (agree / no comment / DISAGREE)
  --settle   with --audit: move each DISAGREE row of function_names_recon.csv to the comment address (dropped when that address
             already has a row of confidence 30 or more, an exact name), and reset function_names_retail.csv at the old address to
             its `carried name was` (method carried:restored) or to an empty name; then run apply_recon_names.py
Since 133rd (2026-11-30, owner's ask): a function that is not EXACT/CALLS takes the address of the `// 0xADDR` comment in the 4
lines above its definition when there is one (port_file pairs a draft by NAME from function_names_retail, which earlier harvests
filled: a wrong row fed itself). Audit 133rd before the fix: 371 draft rows, 161 agree, 194 no comment, 16 DISAGREE (all 16 checked:
the comment was right, e.g. Tank::getEyePosition 0x430cc4 = vtable slot 72, not the 16 B function 0x4309c0).
Score (2026-11-20, against the 54 hand-entered SaveGame rows, SaveGame + SaveGame_p1 + SaveGame_p2): see docs/PROGRESS_LOG.md
nineteenth session; the table's `SaveGame::` prefix for Pilot/Inventory/Campaign is a hand addition the harvester does not make.
Future use: after every accepted S1 class (the agents do not edit tables/)."""
import csv, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OPS = {'bctr': None, 'bdtr': None, 'basg': 'operator=', 'beql': 'operator==', 'bneq': 'operator!=', 'badd': 'operator+', 'bsub': 'operator-',
       'bmul': 'operator*', 'bdiv': 'operator/', 'bsubs': 'operator[]', 'bcall': 'operator()', 'bnew': 'operator new', 'bdele': 'operator delete'}
def demangle(sym):
    if not sym.startswith('@'): return sym.split('$')[0]
    head, _, rest = sym[1:].partition('$')
    q = [x for x in head.split('@')]
    if q[-1] == '':                                    # @Class@$bctr$q...: a special member, named by the code after the first $
        code = rest.split('$')[0]; cls = q[-2] if len(q) > 1 else ''
        nm = cls if code == 'bctr' else '~' + cls if code == 'bdtr' else OPS.get(code) or 'operator$' + code
        return '::'.join(q[:-1] + [nm])
    return '::'.join(q)
PLACEHOLDER = re.compile(r'(^|::)(\w*[Ss]lot_?\d+\w*|unk\w*|sub_[0-9a-fA-F]+|\w+_[0-9a-f]{6})$')
def comment_addr(lines, nm):
    """the `// 0xADDR` comment in the 4 lines above the ONE definition of nm (Class::name or name), or None"""
    pat = re.compile(r'^[^/;]*\b' + re.escape(nm) + r'\s*\(')
    defs = [i for i, l in enumerate(lines) if pat.match(l) and not l.rstrip().endswith(';')]
    if len(defs) != 1: return None                       # overloads (Damage::addPart twice): the name does not tell which
    for i in defs:
            for j in range(i - 1, max(i - 5, -1), -1):
                m = re.match(r'\s*//\s*(0x[0-9a-fA-F]{6})\b', lines[j])
                if m and len(set(re.findall(r'0x[0-9a-fA-F]{6}\b', lines[j]))) > 1: return None   # two addresses (actionCoordinator:
                if m: return m.group(1).lower()                    # "0x45b5d8 is the destructor, 0x45b61c (slot 14)"): ambiguous
            return None
    return None
def settle(moves):
    """133rd: move the wrong draft rows to their comment address (see --settle)"""
    R = ROOT + '/tables/function_names_recon.csv'; rr = list(csv.DictReader(open(R))); rf = list(rr[0].keys())
    T = ROOT + '/tables/function_names_retail.csv'; tr = list(csv.DictReader(open(T))); tf = list(tr[0].keys())
    old = {(m[0], m[1]) for m in moves}; to = {}
    for wa, nm, ca, n in moves: to[(wa, nm)] = ca
    held = {}
    for r in rr:
        try: c_ = float(r['confidence'] or 0)
        except ValueError: c_ = 0
        if (r['addr'], r['name']) not in old: held[r['addr']] = max(held.get(r['addr'], 0), c_)
    out = []; freed = set(); log = []
    for r in rr:
        k = (r['addr'], r['name'])
        if k not in old: out.append(r); continue
        if 'draft' not in r['evidence']: out.append(r); log.append('KEPT (not a draft row) %s %s' % k); continue
        freed.add(r['addr']); ca = to[k]
        if held.get(ca, 0) >= 30: log.append('DROPPED %s %s: %s already holds an exact name' % (k[0], k[1], ca)); continue
        if ca in {x['addr'] for x in out}: out = [x for x in out if x['addr'] != ca or (x['addr'], x['name']) in old]
        r = dict(r, addr=ca, evidence=r['evidence'] + '; address from the draft\'s // 0x comment (133rd; port_file had paired it to %s by name)' % k[0])
        out.append(r); held[ca] = float(r['confidence'] or 0); log.append('MOVED %s %s -> %s' % (k[0], k[1], ca))
    with open(R, 'w', newline='') as f:
        w = csv.DictWriter(f, fieldnames=rf, lineterminator='\n'); w.writeheader(); w.writerows(out)
    still = {x['addr'] for x in out}
    for r in tr:
        if r['addr'] not in freed or r['addr'] in still or not r['method'].startswith('recon:draft'): continue
        m = re.search(r'carried name was ([^;,]+)', r['method'])
        if m: r.update(best_name=m.group(1).strip(), method='carried:restored (133rd; a draft name had been put here by mistake)')
        else: r.update(best_name='', method='start:status', confidence='')
        log.append('RESET %s -> %r' % (r['addr'], r['best_name']))
    with open(T, 'w', newline='') as f:
        w = csv.DictWriter(f, fieldnames=tf, lineterminator='\n'); w.writeheader(); w.writerows(tr)
    print('\n'.join(log))
    subprocess.run([sys.executable, '-I', ROOT + '/scripts/apply_recon_names.py'])
a = sys.argv[1:]; conf = 30
if '--conf' in a: k = a.index('--conf'); conf = int(a[k + 1]); del a[k:k + 2]
dry = '--dry' in a; score = '--score' in a; audit = '--audit' in a; au = [0, 0, 0]; aud = []; moves = []; names = [x for x in a if not x.startswith('--')]
if not names: sys.exit(__doc__)
tab = {r['addr']: r['name'] for r in csv.DictReader(open(ROOT + '/tables/function_names_recon.csv'))}
new = {}; skipped = 0; noaddr = 0; agree = differ = 0; diffs = []
for n in names:
    out = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/port_file.py', n, '--all'], cwd=ROOT + '/work', capture_output=True, text=True).stdout
    src = ''
    for l in out.splitlines():
        if not src and re.match(r'\S+\.cpp: ', l): src = open(os.path.join(ROOT, l.split(':')[0]), encoding='latin-1').read().splitlines()
        m = re.match(r'(\S+)\s+([0-9a-f]{6}|-)\s+(\S+)?\s+\d+\s+\d+\s+(\S+)', l)
        if not m or not ('$q' in m.group(1) or m.group(1).startswith('@')): continue
        if m.group(2) == '-': noaddr += 1; continue
        addr = '0x' + m.group(2); nm = demangle(m.group(1)); exact = m.group(4) in ('EXACT', 'CALLS')
        if '%' in nm: continue                                            # template instances (communals): not a written function
        if not exact:
            ca = comment_addr(src, nm)
            if audit:
                k = 0 if ca == addr else 1 if ca is None else 2; au[k] += 1
                if k == 2: aud.append('%s  %s  comment %s  (%s)' % (addr, nm, ca, n)); moves.append((addr, nm, ca, n))
                continue
            if ca: addr = ca
        elif audit: continue
        if PLACEHOLDER.search(nm): skipped += 1; continue
        if score:
            if addr in tab:
                same = tab[addr] == nm or tab[addr].endswith('::' + nm) or tab[addr] == nm.split('::', 1)[-1]
                agree += same; differ += not same
                if not same: diffs.append('%s table %s | harvested %s' % (addr, tab[addr], nm))
            continue
        if addr in tab or addr in new: continue
        new[addr] = (addr, nm, conf if exact else conf - 10, '%s recon (%s); guess from retail use' % ('exact' if exact else 'draft, not exact', n))
if audit:
    print('audit: %d not-exact rows: %d agree with the comment, %d no comment, %d DISAGREE (the comment address is used)' % (sum(au), *au))
    print('\n'.join(aud))
    if '--settle' in a: settle(moves)
    sys.exit(0)
if score:
    print('score: %d agree, %d differ' % (agree, differ)); print('\n'.join(diffs[:12])); sys.exit(0)
rows = sorted(new.values())
for r in rows[:400 if dry else 0]: print(','.join(map(str, r)))
if not dry and rows:
    with open(ROOT + '/tables/function_names_recon.csv', 'a', newline='') as f: csv.writer(f, lineterminator='\n').writerows(rows)
print('%d new rows%s; %d placeholder names skipped; %d functions without a retail address (unplaced)' % (len(rows), ' (dry)' if dry else '', skipped, noaddr))

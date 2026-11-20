"""Harvest guessed function names from recon files into tables/function_names_recon.csv (rule: every guessed name is recorded).
For each NAME (a recon file stem, as for port_file.py) run `port_file.py NAME --all`, take every function row that has a retail
address, demangle the Borland symbol (constructors, destructors, operator=) and append a row (addr, name, confidence, evidence)
when the address is not in the table yet. Placeholder names (slot numbers, unkNN, sub_ADDR) are skipped and counted.
usage (repo root): .venv/bin/python -I scripts/names_from_recon.py [--conf N] [--dry] [--score] NAME...
  --conf N   confidence for exact functions (default 30; functions that are not exact get N-10)
  --dry      print the rows, write nothing
  --score    do not write: compare the harvested names with the rows the table already has for these addresses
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
a = sys.argv[1:]; conf = 30
if '--conf' in a: k = a.index('--conf'); conf = int(a[k + 1]); del a[k:k + 2]
dry = '--dry' in a; score = '--score' in a; names = [x for x in a if not x.startswith('--')]
if not names: sys.exit(__doc__)
tab = {r['addr']: r['name'] for r in csv.DictReader(open(ROOT + '/tables/function_names_recon.csv'))}
new = {}; skipped = 0; noaddr = 0; agree = differ = 0; diffs = []
for n in names:
    out = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/port_file.py', n, '--all'], cwd=ROOT + '/work', capture_output=True, text=True).stdout
    for l in out.splitlines():
        m = re.match(r'(\S+)\s+([0-9a-f]{6}|-)\s+(\S+)?\s+\d+\s+\d+\s+(\S+)', l)
        if not m or not ('$q' in m.group(1) or m.group(1).startswith('@')): continue
        if m.group(2) == '-': noaddr += 1; continue
        addr = '0x' + m.group(2); nm = demangle(m.group(1)); exact = m.group(4) in ('EXACT', 'CALLS')
        if '%' in nm: continue                                            # template instances (communals): not a written function
        if PLACEHOLDER.search(nm): skipped += 1; continue
        if score:
            if addr in tab:
                same = tab[addr] == nm or tab[addr].endswith('::' + nm) or tab[addr] == nm.split('::', 1)[-1]
                agree += same; differ += not same
                if not same: diffs.append('%s table %s | harvested %s' % (addr, tab[addr], nm))
            continue
        if addr in tab or addr in new: continue
        new[addr] = (addr, nm, conf if exact else conf - 10, '%s recon (%s); guess from retail use' % ('exact' if exact else 'draft, not exact', n))
if score:
    print('score: %d agree, %d differ' % (agree, differ)); print('\n'.join(diffs[:12])); sys.exit(0)
rows = sorted(new.values())
for r in rows[:400 if dry else 0]: print(','.join(map(str, r)))
if not dry and rows:
    with open(ROOT + '/tables/function_names_recon.csv', 'a', newline='') as f: csv.writer(f, lineterminator='\n').writerows(rows)
print('%d new rows%s; %d placeholder names skipped; %d functions without a retail address (unplaced)' % (len(rows), ' (dry)' if dry else '', skipped, noaddr))

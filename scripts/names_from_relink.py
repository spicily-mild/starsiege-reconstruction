#!/usr/bin/env python3
"""Fill empty names in tables/function_names_retail.csv from the swapped Tribes files (cheap item, 2026-11-22): every code public of a
swapped object sits at its relinked address (swaps address + offset, objects of the last check_state --full in work/m4/), and a
swapped Tribes file is byte-identical to retail there, so its (demangled) Tribes name is the shared engine's name for that function.

usage (repo root): .venv/bin/python -I scripts/names_from_relink.py [--dry] [--score] [--replace]
  --replace  also replace a carried name the relink contradicts (not `verified` ones); the old names go to
             tables/names_replaced_relink.csv (addr, old name, method, confidence, relinked name, kind, file)
  --dry    count, write nothing          --score  only compare with the rows that already have a name (the gate)
Only rows with an EMPTY best_name are filled (method `tribes:relinked`, confidence 85); twins (recon/twins/) and Starsiege-only files
(recon/program/code/) are left to names_from_recon.py (their names are guesses); placeholders (sub_ADDR, unkNN, slot numbers) are
skipped. A C symbol loses one leading underscore (`_GFXRenderSpanUVS` -> GFXRenderSpanUVS).
GATE (2026-11-22): scored first against the 2,365 swapped Tribes functions that already had a name: 1,652 equal, 272 equal but for
the namespace the table leaves out (DNet::, SimGui::), 41 destructors the table names without ~, 400 other (399 names carried from
1.004, several of them shifted by one function: 0x669048 table deleteVC / relinked disconnect, 0x668fd0 resolveAddress / deleteVC;
vfunc_N placeholders). Then 2,984 empty names filled (diff: exactly those lines; a second run fills 0; table_lint clean).
Disagreements are left as they are unless --replace is given.
--replace (2026-11-22, the cheap item "carried names that the relink contradicts"): 713 replaced (272 namespace, 41 destructor,
400 other); gate: 711 of the 713 relinked names occur in the Tribes source tree; the two that do not (0x56e168, 0x5b40f8) are
1999-only functions we added to Tribes files under guessed names: set by hand to method recon:guess, confidence 30. A rerun after
new swaps must do the same check (names not in tribes/ are guesses)."""
import csv, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT); sys.path.insert(0, ROOT + '/scripts')
import calibrate as c
src = open('scripts/names_from_recon.py').read()                       # reuse its demangler and placeholder rule (one definition)
ns = {'re': re}; exec(src[src.index('OPS ='):src.index('PLACEHOLDER =')], ns); exec(src[src.index('PLACEHOLDER ='):].split('\n')[0], ns)
demangle, PLACEHOLDER = ns['demangle'], ns['PLACEHOLDER']
T = 'tables/function_names_retail.csv'

def name_of(sym):
    n = demangle(sym)
    if not sym.startswith('@') and n.startswith('_'): n = n[1:]
    return n

def main():
    dry, score = '--dry' in sys.argv, '--score' in sys.argv
    replace = '--replace' in sys.argv; replaced = []
    rows = list(csv.DictReader(open(T, newline=''))); hdr = list(rows[0].keys())
    by = {int(r['addr'], 16): r for r in rows if r['addr'].startswith('0x')}
    filled = skipped = agree = differ = norow = 0; diffs = []
    for l in open('tools/swaps.txt'):
        if not l.strip() or l.lstrip().startswith('#'): continue
        f = l.split()
        if 'recon/twins/' in f[0] or 'recon/program/code/' in f[0]: continue
        stem = os.path.basename(f[0]).rsplit('.', 1)[0]; o = 'work/m4/%s.obj' % stem
        if not os.path.exists(o): continue
        pubs, segs, fix, segn = c.parse_omf(o); text = {k for k, v in segn.items() if v == '_TEXT'}
        for sym, (si, off) in pubs.items():
            if si not in text: continue
            r = by.get(int(f[1], 16) + off)
            if r is None: norow += 1; continue
            n = name_of(sym)
            if PLACEHOLDER.search(n): skipped += 1; continue
            if r['best_name']:
                if r['best_name'].split('(')[0].strip() == n: agree += 1
                else:
                    differ += 1; diffs.append((r['addr'], r['best_name'], n, stem))
                    if replace and r['method'] != 'verified':
                        old = r['best_name'].split('(')[0].strip()
                        kind = ('namespace' if n.endswith('::' + old) else 'destructor' if n.replace('~', '') == old or
                                n.split('::')[-1] == '~' + old.split('::')[-1] else 'other')
                        replaced.append([r['addr'], old, r['method'], r['confidence'], n, kind, stem])
                        r['best_name'] = n; r['method'] = 'tribes:relinked'; r['confidence'] = '85'
                continue
            if score: continue
            r['best_name'] = n; r['method'] = 'tribes:relinked'; r['confidence'] = '85'; filled += 1
    print('names_from_relink: %d empty names filled%s; %d placeholders skipped; already named: %d agree, %d differ; %d publics without a row'
          % (filled, ' (dry run)' if dry or score else '', skipped, agree, differ, norow))
    if score or '--diffs' in sys.argv:
        for d in diffs[:25]: print('  differ %s table %r, relinked %r (%s)' % d)
    if replace:
        kinds = {}
        for x in replaced: kinds[x[5]] = kinds.get(x[5], 0) + 1
        print('replaced (carried name -> relinked name): %d %s%s' % (len(replaced), kinds, ' (dry run)' if dry else ''))
        if not dry:
            with open('tables/names_replaced_relink.csv', 'w', newline='') as fh:
                w = csv.writer(fh, lineterminator='\n')
                w.writerow(['addr', 'old_name', 'old_method', 'old_confidence', 'relinked_name', 'kind', 'file']); w.writerows(replaced)
    if not (dry or score) and (filled or replaced):
        with open(T, 'w', newline='') as fh:
            w = csv.DictWriter(fh, fieldnames=hdr, lineterminator='\n'); w.writeheader(); w.writerows(rows)

if __name__ == '__main__': main()

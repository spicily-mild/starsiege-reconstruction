#!/usr/bin/env python3
"""One table from the structured results of a survey workflow, checked against the status table (probe, 2026-12-05, 174th; script recon/notes/workflow_survey_2026-12-05.js).
The table:
every surveyed function with its state, checked against tables/match_status.csv, and the bytes per state and per kind of next unit.

usage (repo root): python3 -I scripts/probes/survey_table.py JOURNAL.jsonl [--csv OUT.csv] [--units OUT.md] [--cross]
  --verify JOURNAL2  (repeatable) apply the rows of a verify workflow (recon/notes/workflow_survey_verify_2026-12-05.js, labels verify:TAG):
           the verifier's state, file and figures replace the survey's; column `verified` = y (stands) or `was STATE`
  --cross --tag TAG  only the verification list of one survey (disagreements, largest drafts, largest unwritten rows)
  --cross  list the rows where the survey and the text scan of open_functions.py (work/open_functions.csv) disagree on whether a body exists
  JOURNAL  <run folder>/journal.jsonl of the workflow (start records carry key+label, result records key+result)
Checks per returned row (the agents' word is not taken): the address is a row of the status table, it is `unstarted` there, and the
size equals the table's; a row that fails is printed and left out of the sums. An address returned by two surveyors counts once
(the first). Prints per survey: functions and bytes by state, rows refused, and the unit list by kind; then the totals.
Left out: what a surveyor did not return (compare with scripts/probes/open_functions.py START END for its windows: printed as
`not returned` when --windows TAG=START-END,... is given). Percentages are the agents' try_func figures: re-measure a sample.
GATE: none of its own (it only joins); the status-table check above is the gate on its input."""
import csv, json, os, sys, collections
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(ROOT)

def main():
    a = [x for x in sys.argv[1:] if x != '--cross']; out = units = None
    if '--tag' in a: i = a.index('--tag'); del a[i:i + 2]
    vj = []
    while '--verify' in a: i = a.index('--verify'); vj.append(a[i + 1]); del a[i:i + 2]
    if '--csv' in a: i = a.index('--csv'); out = a[i + 1]; del a[i:i + 2]
    if '--units' in a: i = a.index('--units'); units = a[i + 1]; del a[i:i + 2]
    ms = {int(r['addr'], 16): r for r in csv.DictReader(open('tables/match_status.csv'))}
    label = {}; res = {}
    for l in open(a[0], errors='replace'):
        try: d = json.loads(l)
        except ValueError: continue
        if d.get('label'): label[d.get('key')] = d['label']
        if isinstance(d.get('result'), dict): res[d.get('key')] = d['result']
    fix = {}                                                      # addr -> verifier row (a second reader told to refute the survey)
    for j in vj:
        vl = {}
        for l in open(j, errors='replace'):
            try: d = json.loads(l)
            except ValueError: continue
            if d.get('label'): vl[d.get('key')] = d['label']
            if isinstance(d.get('result'), dict) and vl.get(d.get('key'), '').startswith('verify:'):
                for v in d['result'].get('rows') or []:
                    try: fix[int(str(v.get('addr', '')), 16)] = v
                    except ValueError: pass
    moved = collections.Counter(); nver = nch = 0
    seen = {}; rows = []; tot = collections.Counter(); totn = collections.Counter(); allunits = []; per = []
    for k, r in res.items():
        lab = label.get(k, '?')
        if not lab.startswith('survey:'): continue
        tag = lab.split(':', 1)[1]; c = collections.Counter(); n = collections.Counter(); bad = []
        for f in r.get('functions') or []:
            try: ad = int(str(f.get('addr', '')), 16)
            except ValueError: bad.append('%s: no address' % f.get('addr')); continue
            m = ms.get(ad)
            if not m: bad.append('%#x: not a status row' % ad); continue
            if m['status'] != 'unstarted': bad.append('%#x: status %s' % (ad, m['status'])); continue
            if int(m['size']) != int(f.get('size') or 0): bad.append('%#x: size %s, table %s (table taken)' % (ad, f.get('size'), m['size']))
            if ad in seen: bad.append('%#x: also in %s' % (ad, seen[ad])); continue
            seen[ad] = tag; sz = int(m['size']); st = f.get('state', '?'); ver = ''
            v = fix.get(ad)
            if v:
                nver += 1; ver = 'y'
                if v.get('true_state') == 'not_checked' and st != 'not_checked': ver = 'not verified'   # the verifier could not check it: the survey's row stays
                elif v.get('true_state') and (v['true_state'] != st or not v.get('agrees')):
                    if v['true_state'] != st: moved[(st, v['true_state'])] += sz; nch += 1; ver = 'was ' + st
                    st = v['true_state']; f = dict(f)
                    for kk in ('file', 'strict_pct', 'lenient_pct', 'diff_class'):
                        if v.get(kk) not in (None, ''): f[kk] = v[kk]
                    if st == 'unwritten': f['file'] = ''; f.pop('strict_pct', None); f.pop('lenient_pct', None); f['diff_class'] = ''
                    f['measured'] = True; f['note'] = 'verifier: ' + str(v.get('evidence', ''))[:200] + ' | ' + (f.get('note') or '')
            c[st] += sz; n[st] += 1; tot[st] += sz; totn[st] += 1
            rows.append([tag, '%#x' % ad, sz, f.get('name', ''), st, f.get('strict_pct', ''), f.get('lenient_pct', ''), f.get('diff_class', ''),
                         'y' if f.get('measured') else '', f.get('rounds', ''), f.get('file', ''), (f.get('note') or '').replace('\n', ' '), ver])
        per.append((tag, sum(n.values()), sum(c.values()), dict(c), dict(n)))
        print('== %-10s %4d functions %7d B | %s' % (tag, sum(n.values()), sum(c.values()),
              ', '.join('%s %d/%d B' % (s, n[s], c[s]) for s in sorted(c, key=lambda s: -c[s]))))
        for b in bad[:12]: print('     refused/noted: ' + b)
        if len(bad) > 12: print('     ... %d more' % (len(bad) - 12))
        for u in r.get('next_units') or []:
            allunits.append((tag, u.get('kind', '?'), int(u.get('bytes') or 0), u.get('what', ''), u.get('addrs', ''), u.get('needs', ''), u.get('why', '')))
        if r.get('not_covered'): print('     not covered: ' + str(r['not_covered'])[:300])
    print('== total %d functions %d B' % (sum(totn.values()), sum(tot.values())))
    for s in sorted(tot, key=lambda s: -tot[s]): print('   %-16s %5d functions %8d B  %5.1f%%' % (s, totn[s], tot[s], 100.0 * tot[s] / max(1, sum(tot.values()))))
    if vj:
        print('   verifier rows applied: %d checked, %d changed state: %s' % (nver, nch, ', '.join('%s -> %s %d B' % (k[0], k[1], b) for k, b in sorted(moved.items(), key=lambda kv: -kv[1])) or 'none'))
    dd = collections.Counter(); ddn = collections.Counter()
    for r in rows:
        if r[4] == 'draft_diff': dd[r[7] or '?'] += r[2]; ddn[r[7] or '?'] += 1
    print('   draft_diff by class: ' + ', '.join('%s %d/%d B' % (k, ddn[k], dd[k]) for k in sorted(dd, key=lambda k: -dd[k])))
    ku = collections.Counter(); kn = collections.Counter()
    for u in allunits: ku[u[1]] += u[2]; kn[u[1]] += 1
    print('== next units by kind (the surveyors\' bytes; units of one survey may overlap): ' + ', '.join('%s %d/%d B' % (k, kn[k], ku[k]) for k in sorted(ku, key=lambda k: -ku[k])))
    if '--cross' in sys.argv and os.path.exists('work/open_functions.csv'):
        scan = {int(r['addr'], 16): r for r in csv.DictReader(open('work/open_functions.csv'))}
        dis = []
        for r in rows:
            sc = scan.get(int(r[1], 16))
            if not sc: continue
            if r[4] == 'unwritten' and sc['state'] in ('draft', 'second_tier', 'blocker'): dis.append((r[2], r[0], r[1], 'survey unwritten, scan ' + sc['state'], sc['files'][:110]))
            if r[4].startswith('draft') and sc['state'] in ('unwritten', 'named'): dis.append((r[2], r[0], r[1], 'survey %s, scan %s' % (r[4], sc['state']), r[10][:110]))
        dis.sort(reverse=True)
        if '--tag' in sys.argv:                                   # the list a verifier of ONE survey works through
            tg = sys.argv[sys.argv.index('--tag') + 1]; mine = [r for r in rows if r[0] == tg]
            print('== to verify for %s' % tg)
            print('-- A. survey and text scan disagree on whether a body exists (100 B or more):')
            for d in dis:
                if d[1] == tg and d[0] >= 100: print('   %s %d B: %s; files naming the address: %s' % (d[2], d[0], d[3], d[4]))
            print('-- B. the largest draft rows (re-measure): addr size state strict lenient class file')
            for r in sorted([r for r in mine if r[4].startswith('draft')], key=lambda r: -r[2])[:6]: print('   %s %d %s %s %s %s %s' % (r[1], r[2], r[4], r[5], r[6], r[7], r[10]))
            da = {d[2] for d in dis}
            print('-- C. the largest rows called unwritten where the scan agrees (is there really no body, under any name?):')
            for r in sorted([r for r in mine if r[4] == 'unwritten' and r[1] not in da], key=lambda r: -r[2])[:5]: print('   %s %d B %s | %s' % (r[1], r[2], r[3], r[11][:120]))
            print('-- D. rows called not_code or not_checked:')
            for r in mine:
                if r[4] in ('not_code', 'not_checked'): print('   %s %d B %s | %s' % (r[1], r[2], r[4], r[11][:140]))
            return
        print('== cross-check with the text scan (work/open_functions.csv): %d rows disagree, %d B; the largest:' % (len(dis), sum(d[0] for d in dis)))
        for d in dis[:45]: print('   %6d B  %-10s %s  %s  [%s]' % d)
    if out:
        with open(out, 'w', newline='') as f:
            w = csv.writer(f); w.writerow(['survey', 'addr', 'size', 'name', 'state', 'strict_pct', 'lenient_pct', 'diff_class', 'measured', 'rounds', 'file', 'note', 'verified'])
            w.writerows(sorted(rows, key=lambda r: int(r[1], 16)))
        print('wrote %s (%d rows)' % (out, len(rows)))
    if units:
        with open(units, 'w') as f:
            ST = ['unwritten', 'draft_diff', 'draft_same_shape', 'not_code', 'not_checked', 'draft_broken', 'functional']
            f.write('| survey | functions | bytes | ' + ' | '.join(ST) + ' |\n|---|---|---|' + '---|' * len(ST) + '\n')
            for tag, nf, nb, c, n in sorted(per, key=lambda x: -x[2]):
                f.write('| %s | %d | %d | ' % (tag, nf, nb) + ' | '.join(('%d B (%d)' % (c[k], n[k])) if k in c else '' for k in ST) + ' |\n')
            f.write('| all | %d | %d | ' % (sum(totn.values()), sum(tot.values())) + ' | '.join(('%d B (%d)' % (tot[k], totn[k])) if k in tot else '' for k in ST) + ' |\n\n')
            f.write('| survey | kind | bytes | what | addresses | needs | why |\n|---|---|---|---|---|---|---|\n')
            for u in sorted(allunits, key=lambda u: (u[1], -u[2])): f.write('| ' + ' | '.join(str(x).replace('|', '/').replace('\n', ' ') for x in u) + ' |\n')
        print('wrote %s (%d units)' % (units, len(allunits)))

if __name__ == '__main__': main()

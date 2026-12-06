#!/usr/bin/env python3
"""Wave arguments for first-draft units: a unit list (never-written functions in the holes of worked files) becomes the args of the
workflow starsiege-classruns, with one brief per hole and the checks a wave needs (probe, 2026-12-05, 187th).
Why: scripts/wave_items.py drafts items only from the class queue and whole Tribes files; the units of the two surveys (STATUS Next
items 3 and 10) lie in holes between swapped parts of files that were worked before, and the 177th's five waves were composed by hand.

usage (repo root): .venv/bin/python -I scripts/probes/unit_wave_args.py SPEC.json [--wave N] [--date YYYY-MM-DD] [--no-briefs] [--gate]
       .venv/bin/python -I scripts/probes/unit_wave_args.py --check ARGS.json      (2026-12-06: the lib of every item of an args file)
  SPEC.json  {"units": [{wave, name, cls, holes: ["0xLO-0xHI", ...], addrs: ["0x..", ...], family, header, stem, lib?, cap?,
             survey?, what?, facts?, read_first?: [paths], tribes?: [paths], needs?: "run H first", hold?: "why not yet"}]}
             addrs = the never-written functions the unit is for; holes = the free stretches (between swapped files) they lie in
  --wave N   only that wave (default: every wave of the spec); a unit with `hold` is printed and left out of the args
  --date     the date in the args (names the report files; default today)
  --no-briefs  do not run make_brief.py (work/briefs is not kept: without this flag the briefs are made again, about 4 s each)
  --gate     the gate below, nothing written
Per unit it checks, and REFUSES the unit (printed, not in the args) when one fails: every addr is `unstarted` in tables/match_status.csv
and lies in a hole; no hole overlaps a swapped file (tables/split_verified.csv); the span of its holes overlaps no other unit's span in the wave (the workflow refuses that); no other unit of
the wave has the same family; header and stem are free (nothing of that name in recon/); every read_first and tribes path exists.
It adds to `facts`: the open functions of the holes with what the surveys hold for each (open_ranges_*.csv, survey2 rows; a function
with a draft is named as NOT the unit's), the swapped neighbours of each hole, the reports of earlier runs over the holes
(tables/class_runs.csv), and the family line (which headers are never edited). `limits` = the span of the holes with the holes named.
Output: recon/notes/classruns_<date>_w<N>_args.json per wave (an existing file is overwritten only when it holds the same unit names),
one table, and per wave the line to launch it. Left out, printed: units with `hold`, refused units.
GATE (one round, 2026-12-05): the 177th's hand-made item flyerw7 (recon/notes/classruns_2026-12-05_args.json) made again from its
range must name the three swapped files its facts named (flyer_ub4 0x43b4f4, flyer_qb 0x43c3cc, flyer_vh3 0x43d630) as overlaps and
refuse the range as ONE hole, and accept it as the four holes between them: `--gate` prints PASSED (first run: PASSED).
2026-12-06: the unit's `lib` is checked (lib_problem): it must be the folder of the unit's existing file or draft (recon/<lib>/code/<stem>*.cpp), or, with
none, the folder of the swapped files in or next to its holes; else the unit is REFUSED with that reason. Session 188: navmw14 was launched with lib
ts3 though its file lies in recon/program/code. `--check ARGS.json` runs the same rule over an existing args file, one line per item. Left out: the
args FILE of that run says "program" (recon/notes/classruns_2026-12-05_w6_args.json; the slip was made at the launch, not in the file), so --check
of the file refuses nothing; the launch args must be checked before the launch. A lib with no swapped file near the range and no draft is not refused
(nothing to compare). Gate: scripts/probes/runtools_gate.py (d)."""
import csv, datetime, glob, json, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(ROOT)
PY = ROOT + '/.venv/bin/python'


def span(s):
    m = re.match(r'\s*0x([0-9a-fA-F]+)\s*-\s*0x([0-9a-fA-F]+)', s)
    if not m: raise SystemExit('bad hole: %r' % s)
    return int(m.group(1), 16), int(m.group(2), 16)


def load():
    st = {int(r['addr'], 16): r for r in csv.DictReader(open('tables/match_status.csv', newline='', encoding='utf-8'))}
    sw = sorted((int(r['text_start'], 16), int(r['text_end'], 16), r['file']) for r in
                csv.DictReader(open('tables/split_verified.csv', newline='', encoding='utf-8')) if r['text_start'])
    sv = {}
    for p in sorted(glob.glob('recon/notes/reports/open_ranges_*.csv')):
        for r in csv.DictReader(open(p, newline='', encoding='utf-8')): sv[int(r['addr'], 16)] = (r['state'], r.get('file', ''), r.get('name', ''), r.get('strict_pct', ''))
    runs = []
    for r in csv.DictReader(open('tables/class_runs.csv', newline='', encoding='utf-8')):
        for m in re.finditer(r'0x([0-9a-fA-F]+)-0x([0-9a-fA-F]+)', r.get('retail_range') or ''):
            if r.get('report'): runs.append((int(m.group(1), 16), int(m.group(2), 16), r['report']))
    return st, sw, sv, runs


HINT = {}


def hints():
    """addr -> (state, files) of the text scan scripts/probes/open_functions.py (a hint: its gate missed)."""
    os.makedirs('work/prep', exist_ok=True)
    subprocess.run([sys.executable, '-I', 'scripts/probes/open_functions.py', '--csv', 'work/prep/hints.csv'], stdout=subprocess.DEVNULL, check=True)
    for r in csv.DictReader(open('work/prep/hints.csv', newline='', encoding='utf-8')): HINT[int(r['addr'], 16)] = (r['state'], r['files'])


def lib_problem(lib, stem, holes, sw):
    """2026-12-06: the unit's lib must be the folder of its existing file or draft (recon/<lib>/code/<stem>*.cpp); without one, the folder of the
    swapped files that lie in or next to its holes (the nearest before and after each hole, and those inside). -> reason or ''."""
    have = sorted(set(p.split('/')[1] for p in glob.glob('recon/*/code/%s.cpp' % stem) + glob.glob('recon/*/code/%s_*.cpp' % stem)))
    if have: return '' if have == [lib] else 'lib %s is not the folder of the existing file or draft of stem %s (recon/%s/code)' % (lib, stem, '/'.join(have))
    near = set()
    for lo, hi in holes:
        before = [f for a, b, f in sw if b <= lo]; after = [f for a, b, f in sw if a >= hi]
        near |= set(f for a, b, f in sw if a < hi and b > lo) | set(before[-1:]) | set(after[:1])
    libs = sorted(set(f.split('/')[1] for f in near if f.startswith('recon/')))
    if libs and lib not in libs: return 'lib %s is not the lib of the swapped files at the range (by tables/split_verified.csv: %s)' % (lib, ', '.join(libs))
    return ''


def check_args(path, sw):
    """--check ARGS.json: the lib of every item of an existing args file against the same rule. Prints one line per item."""
    bad = 0
    items = json.load(open(path, encoding='utf-8')).get('items', [])
    for i in items:
        m = re.match(r'\s*0x([0-9a-fA-F]+)\s*-\s*0x([0-9a-fA-F]+)', i.get('range', ''))
        if not m: print('  REFUSED  %-12s no range' % i.get('name')); bad += 1; continue
        why = lib_problem(i.get('lib', 'program'), i['stem'], [(int(m.group(1), 16), int(m.group(2), 16))], sw)
        if why: bad += 1
        print('  %-8s %-12s lib %-8s %s' % ('REFUSED' if why else 'ok', i['name'], i.get('lib', 'program'), why))
    print('check %s: %d items, %d refused (nothing else is checked here: a launch that passed other args than this file is not seen)' % (path, len(items), bad))


def check_unit(u, st, sw, sv, runs):
    """-> (problems, info): problems refuse the unit."""
    bad = []; holes = [span(h) for h in u['holes']]
    for lo, hi in holes:
        ov = [(a, b, f) for a, b, f in sw if a < hi and b > lo]
        if ov: bad.append('hole 0x%x-0x%x overlaps swapped %s' % (lo, hi, ', '.join('%s 0x%x' % (os.path.basename(f), a) for a, b, f in ov)))
    for a in u['addrs']:
        ad = int(a, 16); r = st.get(ad)
        if not r: bad.append('%s is no status row' % a)
        elif r['status'] != 'unstarted': bad.append('%s is %s, not unstarted' % (a, r['status']))
        if not any(lo <= ad < hi for lo, hi in holes): bad.append('%s lies in no hole of the unit' % a)
    for p in (u.get('read_first') or []) + (u.get('tribes') or []):
        if not os.path.exists(p): bad.append('path missing: ' + p)
    lib = u.get('lib', 'program')
    why = lib_problem(lib, u['stem'], holes, sw)
    if why: bad.append(why)
    if os.path.exists('recon/include/' + u['header']): bad.append('header exists: recon/include/' + u['header'])
    taken = glob.glob('recon/%s/code/%s.cpp' % (lib, u['stem'])) + glob.glob('recon/%s/code/%s_p*.cpp' % (lib, u['stem']))
    if taken: bad.append('stem taken: ' + taken[0])
    if os.path.exists('work/' + u['name']) or glob.glob('recon/notes/reports/%s_*.md' % u['name']): bad.append('name used before: ' + u['name'])
    want = set(int(a, 16) for a in u['addrs']); openf = []; neigh = []; reps = []
    for lo, hi in holes:
        for ad in sorted(a for a in st if lo <= a < hi and st[a]['status'] == 'unstarted'):
            s = sv.get(ad); sz = int(st[ad]['size'])
            if ad in want: tag = 'YOURS, never written'
            elif s and s[0].startswith('draft'): tag = 'has a draft (%s%s): not yours' % (os.path.basename(s[1]) or 'see the survey', ', strict %s%%' % s[3] if s[3] else '')
            elif s and s[0] == 'not_code': tag = 'not code (type descriptors or an end block)'
            elif HINT.get(ad, ('', ''))[0] in ('draft', 'second_tier', 'blocker', 'functional'): tag = 'the text scan names %s: look for a draft before writing, not yours if one exists' % ' '.join(os.path.basename(x) for x in HINT[ad][1].split()[:3])
            elif sz < 256: tag = 'small, goes with the unit if it is cheap'
            else: tag = 'open, not classed: check before writing'
            openf.append('0x%x (%d B%s): %s' % (ad, sz, ', ' + s[2] if s and s[2] else '', tag))
        before = [f for a, b, f in sw if b <= lo]; after = [f for a, b, f in sw if a >= hi]
        neigh.append('0x%x-0x%x lies after %s and before %s' % (lo, hi, os.path.basename(before[-1]) if before else '-', os.path.basename(after[0]) if after else '-'))
        for a, b, rp in runs:
            if a < hi and b > lo and rp not in reps and os.path.exists(rp): reps.append(rp)
    return bad, {'holes': holes, 'open': openf, 'neigh': neigh, 'reports': reps, 'bytes': sum(int(st[int(a, 16)]['size']) for a in u['addrs'] if int(a, 16) in st)}


def make_item(u, info, briefs):
    holes = info['holes']; lo = min(h[0] for h in holes); hi = max(h[1] for h in holes)
    hs = ', '.join('0x%x-0x%x' % h for h in holes)
    bp = []
    for a, b in holes:
        d = 'work/briefs/u_0x%x' % a
        if briefs:
            r = subprocess.run([PY, '-I', 'scripts/make_brief.py', u['cls'], '0x%x' % a, '0x%x' % b, '--out', d], capture_output=True, text=True)
            if r.returncode: print('  make_brief failed for %s 0x%x: %s' % (u['name'], a, (r.stderr or r.stdout).strip().splitlines()[-1:]))
        got = sorted(glob.glob(d + '/*.md'))
        bp.append(got[0] if got else d + '/' + re.sub(r'[^A-Za-z0-9_]', '_', u['cls']) + '.md')
    fam = u.get('family') or ''
    facts = []
    if u.get('facts'): facts.append(u['facts'])
    facts.append('Open functions of your holes (status table): ' + '; '.join(info['open']) + '.')
    facts.append('Neighbours (swapped, not yours; read them for names and spelling): ' + '; '.join(info['neigh']) + '.')
    if info['reports']: facts.append('Earlier runs over these holes left reports (read the parts on your addresses): ' + ', '.join(info['reports'][:6]) + '.')
    if u.get('survey'): facts.append('Survey report of the group: ' + u['survey'] + '.')
    if u.get('read_first'): facts.append('Read first: ' + ', '.join(u['read_first']) + '.')
    facts.append('FIRST DRAFTS ONLY: write the functions marked YOURS, largest last; a function that has a draft belongs to a later spelling round. '
                 + ('Never edit %s or another existing header: include it, put new declarations and stand-ins in YOUR header, and list every change you need there under requests (member, offset, the retail evidence). ' % fam if fam else '')
                 + 'Before a name, a layout or a stand-in: python3 -I scripts/sources.py WORD (recon/, Tribes, the forks, the June 1999 debug build).')
    what = u.get('what') or '%s: the never-written functions %s (%d B)' % (u['cls'], ', '.join(u['addrs']), info['bytes'])
    it = {'name': u['name'], 'what': what, 'range': '0x%x-0x%x' % (lo, hi),
          'limits': '0x%x-0x%x' % (lo, hi) + (' (only the holes %s; swapped files lie between them)' % hs if len(holes) > 1 else ''),
          'brief': ' and '.join(bp) + (' (one brief per hole)' if len(bp) > 1 else ''), 'header': u['header'], 'stem': u['stem'],
          'facts': ' '.join(facts), 'lib': u.get('lib', 'program'), 'cap': u.get('cap', 60)}
    if u.get('tribes'): it['tribes'] = u['tribes']
    return it


def gate(st, sw, sv, runs):
    one = {'name': 'gate_x', 'cls': 'Flyer', 'holes': ['0x43b290-0x43e59c'], 'addrs': [], 'header': 'gate_x_p.h', 'stem': 'gate_x'}
    bad, _ = check_unit(one, st, sw, sv, runs)
    named = all(any(w in b for b in bad) for w in ('flyer_ub4.cpp 0x43b4f4', 'flyer_qb.cpp 0x43c3cc', 'flyer_vh3.cpp 0x43d630'))
    cut = [0x43b290, 0x43b4f4, None]
    inside = sorted((a, b) for a, b, f in sw if a < 0x43e59c and b > 0x43b290)
    holes = []; cur = 0x43b290
    for a, b in inside:
        if a > cur: holes.append('0x%x-0x%x' % (cur, a))
        cur = max(cur, b)
    if cur < 0x43e59c: holes.append('0x%x-0x%x' % (cur, 0x43e59c))
    two = dict(one, holes=holes)
    bad2, _ = check_unit(two, st, sw, sv, runs)
    ok = named and not [b for b in bad2 if b.startswith('hole')]
    print('GATE flyerw7: one hole refused with the three swapped files named: %s; as %d holes accepted: %s -> %s'
          % (named, len(holes), not [b for b in bad2 if b.startswith('hole')], 'PASSED' if ok else 'MISSED'))


def main():
    a = sys.argv[1:]
    st, sw, sv, runs = load()
    if '--check' in a: check_args(a[a.index('--check') + 1], sw); return
    if '--gate' in a: gate(st, sw, sv, runs); return
    briefs = '--no-briefs' not in a; a = [x for x in a if x != '--no-briefs']
    date = datetime.date.today().isoformat(); only = None
    if '--date' in a: i = a.index('--date'); date = a[i + 1]; del a[i:i + 2]
    if '--wave' in a: i = a.index('--wave'); only = int(a[i + 1]); del a[i:i + 2]
    spec = json.load(open(a[0], encoding='utf-8'))
    hints()
    waves = {}
    for u in spec['units']:
        if only is None or u['wave'] == only: waves.setdefault(u['wave'], []).append(u)
    for w in sorted(waves):
        items = []; fam = {}; spans = []; nb = 0
        print('== wave %d' % w)
        for u in waves[w]:
            if u.get('hold'): print('  HELD     %-12s %s' % (u['name'], u['hold'])); continue
            bad, info = check_unit(u, st, sw, sv, runs)
            f = u.get('family')
            if f and f in fam: bad.append('family %s is taken by %s in this wave' % (f, fam[f]))
            slo = min(h[0] for h in info['holes']); shi = max(h[1] for h in info['holes'])
            for lo2, hi2, n2 in spans:     # the workflow compares the SPANS of the limits and refuses the launch on an overlap
                if slo < hi2 and lo2 < shi: bad.append('span 0x%x-0x%x overlaps the span of %s' % (slo, shi, n2))
            if bad: print('  REFUSED  %-12s %s' % (u['name'], '; '.join(bad))); continue
            if f: fam[f] = u['name']
            spans.append((slo, shi, u['name']))
            items.append(make_item(u, info, briefs)); nb += info['bytes']
            print('  ok       %-12s %-22s %2d fn %6d B  %d holes  family %-18s %s' % (u['name'], u['cls'][:22], len(u['addrs']), info['bytes'], len(info['holes']), f or '-', ('NEEDS ' + u['needs']) if u.get('needs') else ''))
        if not items: print('  no item left'); continue
        out = 'recon/notes/classruns_%s_w%d_args.json' % (date, w)
        if os.path.exists(out):
            old = [i.get('name') for i in json.load(open(out)).get('items', [])]
            if sorted(old) != sorted(i['name'] for i in items): out = out.replace('_args.json', '_args_draft.json')
        json.dump({'date': date, 'items': items}, open(out, 'w', encoding='utf-8'), indent=1)
        print('  %d items, %d B of never-written code -> %s%s' % (len(items), nb, out, '' if briefs else '  (briefs NOT made: run again without --no-briefs before the launch)'))
        print('  launch: Workflow({ name: "starsiege-classruns", args: <the JSON of that file> })')


if __name__ == '__main__': main()

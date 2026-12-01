#!/usr/bin/env python3
"""Draft the items of a wave of class runs (workflow starsiege-classruns, skill parallel-run section 7), 2026-11-27.

Why: the lead spent about 25 requests before the 77th session's wave choosing five queue rows and describing them by hand, and two of
the five turned out to be Tribes files (a third had a Tribes file of the same name). This tool does the choosing steps and says what it
skipped; the lead reads the table, edits `facts`, and launches.

usage (repo root): .venv/bin/python -I scripts/wave_items.py [N] [--date YYYY-MM-DD] [--out PATH] [--no-briefs] [--backports K]
  N (default 5) items. First up to K (default 1) whole Tribes files that retail holds and nothing swaps (tables/tribes_ranges.csv and
  anchored files, scripts/gap_owner.py; "Tribes files first"), then the top open rows of scripts/class_queue.py in its order.
  A queue row is SKIPPED, with one line saying why, when
    - it is blocked: the queue label says so, or a blocker_addr of tables/blockers.csv lies in its open rows;
    - its class or a base is Herc, Tank, Vehicle or StaticShape: runs on herc_p.h, tank_p.h, vehicle_p.h, staticShape_p.h stay single;
    - its open rows lie between swapped parts of ONE file that exists in tribes/ (a back-port to continue, not a class run);
    - no free stretch is left for it (its code lies inside the limits of an earlier item or between swapped files without room).
  For each item: scripts/make_brief.py (a label that is no class gets its named range as START END; --no-briefs: file_bounds.py only,
  the brief is NOT made), `range` = the brief's `file, at least`, `limits` = its `file, may reach`, cut at the other items, at the open
  rows of the other rows it looked at, at recorded runs (tables/class_runs.csv), tables/not_class_runs.csv, tables/tribes_ranges.csv
  and at every swapped file that is not a twin. When swapped files lie INSIDE that, the limits are the one free stretch with the most
  open bytes and the line says what the others hold. `facts` gets: the swapped twin lines inside the limits, existing recon files and
  headers of the same stem, the swapped neighbours, and the Tribes check (tribes_relatives.same_name_files: a Tribes file of the
  class's name makes the item a BACK-PORT with `tribes` set; three or more of the range's strings in one Tribes file is a lead in
  `facts`). name, header and stem are proposed so that nothing of that name exists; every path named is checked.
  Output: one table, one line per skipped row, the self-check, and the draft recon/notes/classruns_<date>_args.json in the workflow's
  format (an existing file is never overwritten: the draft goes beside it as ..._args_draft.json; --out PATH writes elsewhere).
  facts also get (W-063, 144th) the vtable-store check of probes/vtable_store_labels.py: an unstarted function between the swapped
  neighbours that stores the item's own vtable outside its limits (its ctor/dtor, labelled with the file before), and one inside the limits
  that stores another class's vtable (a file boundary?). Tested on vehicleview (ctor 0x4eddb0 found) and the GuiPaletteCtrl lead (0x4e1454).
  The lead still reads each brief's File extent section and edits `facts` and `what`: the limits are a tool's cut, not a file bound.

GATE (2026-11-27, two rounds; details in docs/PROGRESS_LOG.md, 77th session):
  (a) self-check on every run: no two limits overlap, no limit overlaps a swapped non-twin file: PASSED on today's queue (N = 5 and 8).
  (b) today's queue: "Herc float file (not ESPluginInstance; blocked)" is skipped as blocked: PASSED.
  (c) the row "Persistent::TaggedClass<ITRLighting>" 0x5fe430-0x600954 is offered as a BACK-PORT of tribes/darkstar/Interior/code/
      itrcollision.cpp (tables/tribes_ranges.csv), not as a class run: PASSED.
  (d) `range` against older, hand-made args files (scripts/probes/wave_items_gate.py): equal for 17 of 28 items that have a class
      brief (start equal 20, end equal 23); the 11 that differ were not examined (their files have been worked since). The same probe
      replays the Tribes check on the 77th session's five items: 5 of 5 (ircban's two files, shapeview's fearGuiShapeView.cpp, none
      for the other three). Asked was "three items equal": passed; as a measure of the range it is a lower bound of 61%: a draft.
  Round 2 changes: a queue row's open code inside the brief's range no longer cuts the limits (a second row of the same file is named
  in the first item's facts instead: GuiHeadAnimate inside GuiScanxEntry's file); a row whose code reaches into an earlier item's
  limits is cut there or skipped; CHECK THE RANGE when the brief's range misses the open rows (HudDlgChat).
  First run (2026-11-27, N = 8, 18 s for five briefs): it found a Tribes file nobody had named for a queue row, fearGuiIRCHelpControl.cpp
  (0x4c2d18-0x4c3a18, between the swapped fearGuiIRCActiveFormat.cpp and FearGuiIRCTextEdit parts). Known weakness: a swapped file
  whose recon name differs from the Tribes name (fearGuiIRCActiveFormat.cpp = Tribes fearGuiIRCActiveTextFormat.cpp) is offered again.
"""
import csv, datetime, glob, json, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT); sys.path.insert(0, ROOT + '/scripts')
PY = ROOT + '/.venv/bin/python'
FAMILY = {'Herc': 'herc_p.h', 'Tank': 'tank_p.h', 'Vehicle': 'vehicle_p.h', 'StaticShape': 'staticShape_p.h'}


def hx(a, b): return '0x%x-0x%x' % (a, b)


def verified():
    """[(lo, hi, recon path)] of the swapped files (tables/split_verified.csv, written by the last full check), sorted."""
    v = []
    for r in csv.DictReader(open('tables/split_verified.csv', newline='', encoding='utf-8')):
        if r['text_start']: v.append((int(r['text_start'], 16), int(r['text_end'], 16), r['file']))
    return sorted(v)


def bounds(label, lo=None, hi=None):
    """(at least, may reach) of scripts/file_bounds.py for a class or a range; None where it prints none."""
    o = subprocess.run(['python3', '-I', 'scripts/file_bounds.py'] + ([hex(lo), hex(hi)] if lo is not None else [label]),
                       capture_output=True, text=True).stdout
    return from_text(o)


def from_text(o):
    m = re.search(r'file, at least\s+0x([0-9a-f]+)-0x([0-9a-f]+)', o); m2 = re.search(r'file, may reach\s+0x([0-9a-f]+)-0x([0-9a-f]+)', o)
    return ((int(m.group(1), 16), int(m.group(2), 16)) if m else None, (int(m2.group(1), 16), int(m2.group(2), 16)) if m2 else None)


def lower_first(s):
    """GuiScanxEntry -> guiScanxEntry, ESBeamRenderImage -> esBeamRenderImage, IRCBan -> ircBan"""
    n = len(re.match(r'[A-Z]*', s).group())
    return s.lower() if n == len(s) else s[:1].lower() + s[1:] if n <= 1 else s[:n - 1].lower() + s[n - 1:]


def free_name(want, taken, exists):
    n = want; k = 2
    while n.lower() in taken or exists(n): n = '%s%d' % (want, k); k += 1
    taken.add(n.lower()); return n


def main():
    a = sys.argv[1:]
    if '-h' in a or '--help' in a:   # 2026-11-27: --help used to run the tool and write a draft
        print(__doc__); return
    def opt(k, d):
        if k in a: i = a.index(k); v = a[i + 1]; del a[i:i + 2]; return v
        return d
    date = opt('--date', datetime.date.today().isoformat()); outp = opt('--out', None); nback = int(opt('--backports', 1))
    briefs = '--no-briefs' not in a; a = [x for x in a if not x.startswith('--')]
    N = int(a[0]) if a else 5
    import class_queue as CQ, gap_owner as G, tribes_relatives as TR
    sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'probes'))
    MS = list(csv.DictReader(open('tables/match_status.csv', newline='', encoding='utf-8', errors='replace')))
    ver = verified(); solid = [v for v in ver if not v[2].startswith('recon/twins/')]
    rtti = {r['name']: r for r in csv.DictReader(open('tables/rtti_classes_retail.csv', newline='', encoding='utf-8', errors='replace'))}
    blk = []
    for r in csv.DictReader(open('tables/blockers.csv', newline='', encoding='utf-8', errors='replace')):
        blk += [(int(x, 16), r['file']) for x in re.findall(r'0x[0-9a-fA-F]{6,8}', r['blocker_addr'])]
    parked = {}
    for l in open('tools/swaps.txt', encoding='utf-8', errors='replace'):
        m = re.search(r'recon/\S+/(\w+)\.(cpp|asm)', l)
        if m and l.lstrip().startswith('#'): parked[m.group(1).lower()] = (re.search(r'parked \((.*?)\): recon/', l) or [0, '?'])[1]
    swapped = {G.norm(n) for n in G.swapped_names()}
    tribes_cpp = {}
    for d, _, fs in os.walk('tribes'):
        for f in fs:
            if f.lower().endswith(('.cpp', '.c', '.asm')): tribes_cpp.setdefault(G.base(f), os.path.join(d, f))
    ranked, tails, _ = CQ.ranking()
    skipped = []; items = []; taken_names = set(); taken_stems = set(); taken_hdrs = set()
    cand = []                                       # (kind, label, open lo, open hi, open rows, tribes paths)
    # 1. whole Tribes files that nothing swaps (Tribes files first)
    back = sorted(G.credit().items(), key=lambda kv: -kv[1]['open'])
    for k, v in back:
        if not v['open']: continue
        path = 'tribes/' + v['tu']
        real = next((p for p in (path, tribes_cpp.get(G.base(v['tu']), '')) if p and os.path.exists(p)), None)
        lo, hi = min(x[0] for x in v['ranges']), max(x[1] for x in v['ranges'])
        why = None
        if k in parked: why = 'parked in tools/swaps.txt (%s)' % parked[k][:70]
        elif not real: why = 'its Tribes file %s is not under tribes/' % path
        elif any(lo <= x < hi for x, _ in blk): why = 'blocked: tables/blockers.csv has %s in its range' % ', '.join(sorted({f for x, f in blk if lo <= x < hi}))[:80]
        elif v['open'] < 1500: why = 'only %d B unstarted: a lead\'s own job, not an agent\'s' % v['open']
        elif len([c for c in cand if c[0] == 'backport']) >= nback: why = 'a whole unported Tribes file, %d B unstarted: over --backports %d, offer it in the next wave' % (v['open'], nback)
        if why: skipped.append('Tribes file %-22s %s %6d B unstarted: %s' % (k, hx(lo, hi), v['open'], why)); continue
        cand.append(('backport', k, lo, hi, None, [real]))
    # 2. the class queue in its order
    looked = []
    for row in ranked:
        if len(cand) >= N + 6: break                # a few spare rows: some lose their room when the limits are cut
        cls = row[1]; q = CQ.open_rows(cls)
        if not q: continue
        lo, hi, rows = CQ.cluster(q); ob = sum(int(r['size']) for r in rows); looked.append((lo, hi, cls))
        names = [c for c in re.sub(r' \[.*\]$', '', cls).split('+')]
        why = None
        fam = next((f for c in names for f in FAMILY if c == f or c.startswith(f + '::') or any(b.split('@')[0] == f for b in rtti.get(c, {}).get('bases', '').split(';'))), None)
        inb = sorted({f for x, f in blk if lo <= x < hi})
        prev = max((v for v in solid if v[1] <= lo), key=lambda v: v[1], default=None); nxt = min((v for v in solid if v[0] >= hi), key=lambda v: v[0], default=None)
        if 'blocked' in cls.lower(): why = 'blocked (the queue label says so)'
        elif inb: why = 'blocked: tables/blockers.csv has %s inside its open rows' % ', '.join(inb)[:90]
        elif fam: why = 'class family %s: runs on %s stay single (skill parallel-run section 7)' % (fam, FAMILY[fam])
        elif prev and nxt and G.norm(G.base(prev[2])) == G.norm(G.base(nxt[2])) and G.norm(G.base(prev[2])) in tribes_cpp:
            why = 'between swapped parts of ONE Tribes file (%s .. %s; %s): a back-port to continue, not a class run' % (
                os.path.basename(prev[2]), os.path.basename(nxt[2]), tribes_cpp[G.norm(G.base(prev[2]))])
        if why: skipped.append('%-46s %s %6d B open: %s' % (cls[:46], hx(lo, hi), ob, why)); continue
        cand.append(('class', cls, lo, hi, rows, []))
    # 3. range, limits, names
    obst = [(v[0], v[1], os.path.basename(v[2])) for v in solid]
    obst += [(lo, hi, 'recorded run') for lo, hi in CQ.WORKED] + [(lo, hi, 'not_class_runs: ' + n[:30]) for lo, hi, n, _ in CQ.NOT_RUNS]
    placed = [(lo, hi, tu) for lo, hi, tu, _ in G.placed()]
    for kind, label, lo, hi, rows, tpaths in cand:
        if len(items) >= N: skipped.append('%-46s %s: fits the rules, not needed for N = %d (next wave)' % (label[:46], hx(lo, hi), N)); continue
        names = [c for c in re.sub(r' \[.*\]$', '', label).split('+')]
        first = names[0]; is_class = kind == 'class' and (first in rtti or any(r['tu'] == 'class:' + label for r in rows[:1]))
        named = next(((l, h) for l, h, n, *_ in CQ.RELABEL if label.startswith(n)), None) or next(((l, h) for l, h, n in CQ.FILE_RUNS if n == label), None)
        if kind == 'backport': bl, bh = lo, hi; brief_arg = [label, hex(lo), hex(hi)]
        elif is_class and not named: bl = bh = None; brief_arg = [first]
        else: bl, bh = named or (lo, hi); brief_arg = [label, hex(bl), hex(bh)]
        brief = 'work/briefs/%s.md' % brief_arg[0].replace('::', '_')
        if briefs:
            o = subprocess.run([PY, '-I', 'scripts/make_brief.py'] + brief_arg, capture_output=True, text=True)
            if not os.path.exists(brief) or o.returncode: skipped.append('%-46s %s: make_brief.py failed: %s' % (label[:46], hx(lo, hi), (o.stdout + o.stderr).strip()[-120:])); continue
            least, reach = from_text(open(brief, encoding='utf-8', errors='replace').read())
        else: least, reach = bounds(first, bl, bh)
        if kind == 'backport': least = least or (lo, hi)
        if not least: least = (lo, hi)
        if not reach: reach = least
        rng = least; note0 = ''
        if not (rng[0] < hi and lo < rng[1]):        # file_bounds.py went astray (a merged run whose first rows are stubs elsewhere)
            note0 = 'CHECK THE RANGE: the brief\'s `file, at least` %s does not hold the open rows %s; range and limits were set from the open rows.' % (hx(*rng), hx(lo, hi))
            rng = (lo, hi); reach = (lo, hi)
        L, H = min(reach[0], rng[0], lo), max(reach[1], rng[1], hi)
        # cut at everything that is not this item's: outside its open rows the nearest obstacle on each side wins
        others = [(x, y, 'item ' + i['name']) for i in items for x, y in [i['_lim']]] + [(x, y, 'queue row ' + c[:24]) for x, y, c in looked if c != label and not (x <= lo and hi <= y)] \
            + [(x, y, 'Tribes file ' + os.path.basename(t)) for x, y, t in placed if not (kind == 'backport' and x == lo)]
        inside = []
        for x, y, what in obst + others:
            q = what.startswith('queue row')          # another row's open code inside the brief's `at least` is this file's by the brief: no cut
            if y <= (min(lo, rng[0]) if q else lo): L = max(L, y)
            elif x >= (max(hi, rng[1]) if q else hi): H = min(H, x)
            elif what.startswith(('item', 'recorded', 'queue row', 'not_class', 'Tribes file')):
                if x <= lo and y >= hi and not q: inside.append((x, y, what))          # wholly inside another's ground: no room
            else: inside.append((x, y, what))
        note = ''
        solid_in = sorted((x, y, w) for x, y, w in inside if not w.startswith(('item', 'recorded', 'queue row', 'not_class', 'Tribes file')))
        host = next((i for i in items if i['_lim'][0] <= lo and hi <= i['_lim'][1]), None)
        if host:                                     # the earlier item's brief already reaches over these rows: probably one file, one agent
            host['facts'] += ' Also inside your limits: the queue row "%s" (%s, %d B open): by your brief\'s range probably the same file; decide from evidence and report.' % (
                label[:60], hx(lo, hi), sum(int(r['size']) for r in rows) if rows else hi - lo)
            skipped.append('%-46s %s: inside the limits of item %s (the briefs\' ranges overlap: probably one file); named in that item\'s facts' % (label[:46], hx(lo, hi), host['name'])); continue
        if any(w.startswith(('item', 'Tribes file')) for _, _, w in inside):
            skipped.append('%-46s %s: no room: its open rows lie inside %s' % (label[:46], hx(lo, hi), '; '.join(sorted({w for _, _, w in inside if w.startswith(('item', 'Tribes file'))}))[:80])); continue
        if solid_in:                                 # swapped files inside: the free stretch with the most open bytes
            cuts = [L] + [p for x, y, _ in solid_in for p in (x, y)] + [H]
            holes = [(cuts[i], cuts[i + 1]) for i in range(0, len(cuts), 2) if cuts[i + 1] > cuts[i]]
            ms = rows if rows is not None else []
            def ob(h): return sum(int(r['size']) for r in ms if h[0] <= int(r['addr'], 16) < h[1]) if ms else h[1] - h[0]
            holes.sort(key=ob, reverse=True)
            if not holes or not ob(holes[0]): skipped.append('%-46s %s: no free stretch between the swapped files inside it' % (label[:46], hx(lo, hi))); continue
            L, H = holes[0]
            rest = [(h, ob(h)) for h in holes[1:] if ob(h)]
            note = 'Swapped files lie inside the file range (%s): your limits are the free stretch with the most open code%s.' % (
                ', '.join('%s %s' % (w, hx(x, y)) for x, y, w in solid_in[:4]) + (' and %d more' % (len(solid_in) - 4) if len(solid_in) > 4 else ''),
                '; other free stretches, NOT yours: ' + ', '.join('%s %d B' % (hx(*h), b) for h, b in rest[:4]) if rest else '')
        for i in items:                              # open rows that reach into an earlier item's limits: that part is the other agent's
            x, y = i['_lim']
            if not (x < H and L < y): continue
            if x <= lo < y: L = max(L, y)
            elif x < hi <= y: H = min(H, x)
            elif y - L >= H - y: H = min(H, x)
            else: L = max(L, y)
        allb = sum(int(r['size']) for r in rows) if rows else hi - lo
        left = sum(int(r['size']) for r in rows if L <= int(r['addr'], 16) < H) if rows else max(0, min(H, hi) - max(L, lo))
        if H - L < 16 or left * 2 < allb:
            skipped.append('%-46s %s: no room: %d of its %d open bytes are left after the cuts (earlier items, swapped files); with the item that holds the rest, or next wave' % (label[:46], hx(lo, hi), left, allb)); continue
        # the Tribes check
        tribes = list(tpaths); lead = ''
        if kind == 'class':
            for c in names[:8]:
                for p in TR.same_name_files(c):
                    if p not in tribes: tribes.append(p)
            sw_t = [p for p in tribes if G.norm(G.base(p)) in swapped]; tribes = [p for p in tribes if p not in sw_t]
            if sw_t: lead += ' A Tribes file of the class\'s name is swapped already (%s): these rows are its rest or another file, decide first.' % ', '.join(sw_t)
            try:
                _, rank = TR.relatives('-', max(L, rng[0]), min(H, rng[1]))
                if rank and len(rank[0][1]) >= 3 and rank[0][0] not in tribes:
                    lead += ' TRIBES RELATIVE? %s holds %d of the range\'s strings: read it first (scripts/tribes_relatives.py).' % (rank[0][0], len(rank[0][1]))
            except Exception as e: lead += ' (tribes_relatives failed: %s)' % e
        bp = bool(tribes)
        # names
        last = first.split('::')[-1]                  # a generic last name takes its namespace along: InputConfig::Plugin -> InputConfigPlugin
        cname = first.replace('::', '') if kind == 'class' and is_class and '::' in first and not first.startswith('SimGui::') and (len(last) < 8 or last in ('Plugin', 'Delegate', 'Manager', 'Persistent')) else last
        core = re.sub(r'[^A-Za-z0-9]', '', (os.path.basename(tribes[0]).rsplit('.', 1)[0] if bp else cname if is_class else re.sub(r'\(.*?\)', '', label).title()))[:28]
        short = re.sub(r'^(feargui|simgui|gui|sim|hud|es)(?=.{4})', '', core.lower())[:12] or core.lower()[:12]
        name = free_name(short, taken_names, lambda n: os.path.exists('work/' + n) or glob.glob('recon/notes/reports/%s_*.md' % n) or os.path.exists('recon/program/tools_' + n))
        if bp:
            stem0 = os.path.basename(tribes[0]).rsplit('.', 1)[0]; d = tribes[0].split('/')
            lib = d[2].lower() if len(d) > 3 and d[1] == 'darkstar' and os.path.isdir('recon/' + d[2].lower()) else 'program'
        else:
            stem0 = ('simGui' + core[3:] if first.startswith('SimGui::') and core.startswith('Gui') else lower_first(core)); lib = 'program'
        have = sorted(glob.glob('recon/*/code/%s.cpp' % stem0) + glob.glob('recon/*/code/%s_p*.cpp' % stem0) + glob.glob('recon/*/code/%s_m*.cpp' % stem0))
        stem = free_name(stem0, taken_stems, lambda n: bool(glob.glob('recon/*/code/%s.cpp' % n) + glob.glob('recon/*/code/%s_p*.cpp' % n)))
        hdr0 = lower_first(core) + '_p.h'
        incs = {f.lower(): f for f in os.listdir('recon/include')}
        hdr = free_name(hdr0[:-4], taken_hdrs, lambda n: (n + '_p.h').lower() in incs) + '_p.h'
        related = sorted(f for l, f in incs.items() if l.startswith(lower_first(core).lower()[:max(6, len(core) - 2)]))[:4]
        # facts
        facts = []
        if note0: facts.append(note0)
        if note: facts.append(note)
        tw = [v for v in ver if v[2].startswith('recon/twins/') and L <= v[0] < H]
        for x, y, f in tw: facts.append('Swapped twin inside your limits: %s (%s): copy its code into your part and report the twin line to drop; never edit it.' % (f, hx(x, y)))
        if have: facts.append('Existing files of this stem (read first, never edit; request changes): %s.' % ', '.join(have[:6]))
        if kind == 'class' and '::' in first and not first.startswith('SimGui::'):      # a nested class: the outer class's files may hold the rest
            outer = first.split('::')[0].lower(); of = sorted(f for f in glob.glob('recon/*/code/*.cpp') if os.path.basename(f).lower().startswith(outer))
            if of: facts.append('Files of the outer class %s exist (%s): your rows may be the rest of that file; read them first.' % (first.split('::')[0], ', '.join(of[:5])))
        if related: facts.append('Headers in recon/include with a like name (scripts/sources.py first; include, never edit): %s.' % ', '.join(related))
        pv = max((v for v in solid if v[1] <= L), key=lambda v: v[1], default=None); nx = min((v for v in solid if v[0] >= H), key=lambda v: v[0], default=None)
        if pv: facts.append('Nearest swapped file before your limits: %s %s (not yours).' % (pv[2], hx(pv[0], pv[1])))
        if nx: facts.append('Nearest swapped file after them: %s %s (not yours).' % (nx[2], hx(nx[0], nx[1])))
        if lead: facts.append(lead.strip())
        try:            # W-062/W-063 (144th): a ctor/dtor carries the class whose vtable it stores; queue labels put a file's ctor in the file before
            import vtable_store_labels as VS
            shorts = {re.sub(r'^.*::', '', re.sub(r'<.*>', '', c)) for c in names}
            wlo = pv[1] if pv else L - 0x200; whi = nx[0] if nx else H + 0x200
            for r in MS:
                a = int(r['addr'], 16)
                if not (wlo <= a < whi) or r['status'] != 'unstarted': continue
                c = VS.last_store(a, int(r['size']))
                if not c or c.endswith('Event'): continue
                mine = re.sub(r'^.*::', '', c) in shorts
                if mine and not (L <= a < H): facts.append('VTABLE STORE OUTSIDE YOUR LIMITS: 0x%x (%s B, unstarted) stores the vtable of %s, your class: probably your ctor/dtor; the lead decides whether your limits take it (report it).' % (a, r['size'], c))
                elif not mine and L <= a < H and '::' not in c: facts.append('Inside your limits 0x%x (%s B) stores the vtable of %s (not your class): a ctor of another file? A file boundary may sit there.' % (a, r['size'], c))
        except Exception as e: facts.append('(vtable store check failed: %s)' % e)
        if bp: what = 'BACK-PORT of the Tribes file%s %s to the retail 1.000 form%s' % ('s' if len(tribes) > 1 else '', ', '.join(tribes), '' if kind == 'backport' else ' (queue row %s)' % label[:60])
        elif is_class: what = 'the class%s %s and %s file' % ('es' if len(names) > 1 else '', ', '.join(names[:5]) + (' and %d more' % (len(names) - 5) if len(names) > 5 else ''), 'their' if len(names) > 1 else 'its')
        else: what = 'the %s' % label
        it = {'name': name, 'what': what, 'range': hx(*rng), 'limits': hx(L, H), 'brief': brief, 'header': hdr, 'stem': stem}
        if lib != 'program': it['lib'] = lib
        if bp: it['tribes'] = tribes
        it['facts'] = ' '.join(facts)
        it['_lim'] = (L, H); it['_kind'] = 'BACK-PORT' if bp else 'class run'; it['_open'] = sum(int(r['size']) for r in rows if L <= int(r['addr'], 16) < H) if rows else G.unstarted(G.load()[1], L, H)
        it['_label'] = label
        items.append(it)
    # 4. checks: paths, overlap, swapped files inside the limits
    bad = []
    for it in items:
        for p in ([it['brief']] if briefs else []) + it.get('tribes', []) + re.findall(r'\b(?:recon|tribes)/[\w./-]+\.(?:cpp|h|asm)\b', it['facts']):
            if not os.path.exists(p): bad.append('%s: path not found: %s' % (it['name'], p))
        if os.path.exists('recon/include/' + it['header']): bad.append('%s: header exists already: %s' % (it['name'], it['header']))
        if glob.glob('recon/*/code/%s.cpp' % it['stem']): bad.append('%s: source exists already: %s.cpp' % (it['name'], it['stem']))
        for x, y, f in solid:
            if x < it['_lim'][1] and it['_lim'][0] < y: bad.append('%s: limits %s overlap the swapped file %s %s' % (it['name'], it['limits'], f, hx(x, y)))
    for i, p in enumerate(items):
        for q in items[i + 1:]:
            if p['_lim'][0] < q['_lim'][1] and q['_lim'][0] < p['_lim'][1]: bad.append('limits overlap: %s and %s' % (p['name'], q['name']))
    print('%-12s %-10s %-19s %-19s %7s  %-24s %s' % ('name', 'kind', 'range (at least)', 'limits', 'open B', 'header, stem', 'what'))
    for it in items:
        print('%-12s %-10s %-19s %-19s %7d  %-24s %s%s' % (it['name'], it['_kind'], it['range'], it['limits'], it['_open'], (it['header'] + ', ' + it['stem'])[:24],
              'CHECK THE RANGE (facts). ' if 'CHECK THE RANGE' in it['facts'] else '', it['what'][:90]))
    print('skipped or left for later (%d):' % len(skipped))
    for s in skipped: print('  ' + s[:230])
    whole = {G.base(c[5][0]) for c in cand if c[0] == 'backport'} | {k for k, v in back}
    t = sorted((x for x in tails if G.base(x[3]) not in whole), key=lambda x: -x[2])
    print('not looked at: %d queue rows after the first %d; %d rows of class_queue.py\'s Tribes-file section that are tails of partly swapped files (%d B%s): back-ports to continue, one agent each'
          % (len(ranked) - len(looked), len(looked), len(t), sum(x[2] for x in t), ': ' + ', '.join('%s %d B' % (os.path.basename(x[3]), x[2]) for x in t[:5]) if t else ''))
    print('self-check: %s' % ('PASSED: %d items, no two limits overlap, no limit overlaps a swapped non-twin file, every named path exists, no proposed header or source exists' % len(items)
                              if not bad else 'FAILED'))
    for b in bad: print('  ' + b)
    out = {'date': date, 'items': [{k: v for k, v in it.items() if not k.startswith('_')} for it in items]}
    if not briefs: print('NO BRIEFS were made (--no-briefs): the items name brief files that do not exist; nothing is written')
    else:
        path = outp or 'recon/notes/classruns_%s_args.json' % date
        if os.path.exists(path) and not outp: path = path[:-5] + '_draft.json'
        with open(path, 'w', encoding='utf-8') as f:
            f.write('{"date": %s, "items": [\n' % json.dumps(date) + ',\n'.join(' ' + json.dumps(i, ensure_ascii=False) for i in out['items']) + '\n]}\n')
        print('draft written: %s (edit `what` and `facts`, read each brief\'s File extent section, then launch; skill parallel-run section 7)' % path)
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()

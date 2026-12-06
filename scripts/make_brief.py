"""Brief for one Starsiege-only class run (plan §6a step 2, file-level as the E1 pilot taught): everything a matcher needs in ONE file,
so an attempt starts from the brief instead of from the whole project. Written to work/briefs/<CLASS>.md (git-ignored; regenerate).
Sections: RTTI rows (size, bases, subclasses), the vtable beside its base (class_vtable.py), the run's functions with their strings and
callees (blockmap.py), Tribes headers that declare the base classes (for structure and names), and the Ghidra decompilation of every
function of the run. The retail bytes are not copied in: compare with scripts/funcdiff.py / port_file.py after each compile.
usage: .venv/bin/python -I scripts/make_brief.py CLASS [START END] [--out DIR] [--dry] [--no-cut]
(--dry prints the range, the function count and the cut notes only; --no-cut gives the old range; --out writes the brief to DIR, default work/briefs.)
Cuts (2026-11-30, only when START END are not given; the "File extent" section says where it cut and why): the range stops at the first of
a function used as vtable user by >= 3 classes (the shared TaggedClass/type-descriptor block, 0x4c5d4c), a type-descriptor end hint, a swapped
file of tables/split_verified.csv that is not the class's own, or the start of another class's class run (tables/split_map.csv); it starts after
such a file ending inside the range, and it is extended over the class's own swapped parts and its other class-run rows (GuiPhoneList).
Gate (2026-11-30, 11 accepted runs of tables/class_runs.csv with one retail_range, functions of the brief's range against the functions in
that range): before 46 truth functions missing and 814 extra, after 23 missing and 18 extra (GuiIRCView 770 -> 41 functions against the
queue's 41, 11 missing because the run's range starts at 0x4c4034, before the core; FireChainController, AddrList exact 12/20; PhoneList 3 -> 26
of 25; PlayerList 19 of 18; ShapeView 41 of 51 and YNButton/ScanxEntry misses are file starts that file_bounds does not give). Round 1.
A class that starts no class run (it sits inside a merged run `class:A+B+C`, e.g. the HUD meters) gets its range from
`file_bounds.py CLASS` (2026-11-25: first vtable user to the GUI file-end marker; gate there), so START END are needed only to overrule.
START/END default (since 2026-11-20): the class run in tables/class_queue.py's sense, widened to scripts/file_bounds.py's `file, at least`
range (the constructor is often before the run). The brief's section "File extent" prints that tool's evidence and lists the functions
up to `may reach` without decompiling them: the range is a lower-bound hint, read the neighbours before deciding the file.
Section "Ladder" (2026-11-30): class_history.py sizes/slots per build and the tables/ladder_lineage.tsv renames of the class
(gate: the SimGui::HudDlgChat brief names SimGui::HudChat and build 0064: met); ladder_strings_absent.tsv is not built, the section says so.
Section "Tribes relatives" (2026-11-23): scripts/tribes_relatives.py (class name and strings in tribes/; gate 90% first, 95% top 3).
Section "Our sources" (2026-11-25): scripts/sources.py for the class and each base (recon/include first; gate in its docstring).
Section "Twin code" (2026-11-20): twin-job functions of the range (recon/twins/results.csv, SAME-SHAPE) to copy.
Section "Game evidence" (2026-11-22): for the commands the range handles, the lab's findings (tables/from_lab_engine_facts.csv) and the
1.000 sweep answers that are not usage/ran; measured that day: 24 handler commands have lab rows (120 rows), ESBasePlugin 16, HercPlugin 6.
Section "Script evidence" (2026-11-20): rows of the scripting project's tables at retail addresses (tables/*_retail.csv from
retail_tables.py) that fall in the range: console commands with usage text, script argument -> member offset, guessed names.
Section "Script field names" (2026-11-29): retail registerData names by offset for the class and its bases (tables/script_fields_retail.csv);
checked on TrainingMission (10 rows), IRCChannel (2), Pilot (74). Score: a lookup, not a classifier; on InputConfig::Plugin all 5 command cases sit inside the plugin's consoleCallback 0x40ca3c."""
import csv, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
PY = ROOT + '/.venv/bin/python'
_flags = [a for a in sys.argv[1:] if a in ('--dry', '--no-cut')]; sys.argv = [a for a in sys.argv if a not in ('--dry', '--no-cut')]
_od = None
if '--out' in sys.argv: _i = sys.argv.index('--out'); _od = sys.argv[_i + 1]; del sys.argv[_i:_i + 2]
if len(sys.argv) < 2 or sys.argv[1].startswith('-'): sys.exit(__doc__)
cls = sys.argv[1]; given = len(sys.argv) > 3; explicit = given
def run(*a):
    p = subprocess.run([PY, '-I'] + list(a), cwd=ROOT, capture_output=True, text=True, errors='replace'); return (p.stdout + p.stderr).rstrip()
ms = list(csv.DictReader(open(ROOT + '/tables/match_status.csv', newline='', encoding='utf-8', errors='replace')))
if len(sys.argv) > 3: lo, hi = int(sys.argv[2], 16), int(sys.argv[3], 16)
else:
    rr = [r for r in ms if r['tu'].startswith('class:') and r['tu'][6:].split('+')[0] == cls]
    if not rr:                                                          # a class inside a merged run (`class:A+B+C`, the HUD meters):
        fb0 = subprocess.run(['python3', '-I', 'scripts/file_bounds.py', cls], cwd=ROOT, capture_output=True, text=True)   # first vtable user to the
        m0 = re.search(r'class range\s+(0x[0-9a-f]+)-(0x[0-9a-f]+)\s+\((.*)\)', fb0.stdout)                                 # GUI file-end marker
        if not m0: sys.exit((fb0.stdout + fb0.stderr).strip() or 'no class run starts with %s; give START END' % cls)
        lo, hi = int(m0.group(1), 16), int(m0.group(2), 16); given = True
        print('range %#x-%#x taken from file_bounds.py: %s' % (lo, hi, m0.group(3)))
    else:
        rr.sort(key=lambda r: int(r['addr'], 16)); cl = [[rr[0]]]          # rows of a run can be scattered (a stray ctor elsewhere):
        for r in rr[1:]:                                                    # keep the cluster with the most bytes (gaps under 4 KB)
            if int(r['addr'], 16) - int(cl[-1][-1]['addr'], 16) - int(cl[-1][-1]['size']) < 0x1000: cl[-1].append(r)
            else: cl.append([r])
        rr = max(cl, key=lambda c: sum(int(r['size']) for r in c))
        lo = int(rr[0]['addr'], 16); hi = int(rr[-1]['addr'], 16) + int(rr[-1]['size'])
fb = subprocess.run(['python3', '-I', 'scripts/file_bounds.py'] + ([hex(lo), hex(hi)] if given else [cls]), cwd=ROOT, capture_output=True, text=True).stdout
ml, mh = lo, hi
m = re.search(r'file, at least\s+(0x[0-9a-f]+)-(0x[0-9a-f]+)', fb); m2 = re.search(r'file, may reach\s+(0x[0-9a-f]+)-(0x[0-9a-f]+)', fb)
if m and not given: lo, hi = min(lo, int(m.group(1), 16)), max(hi, int(m.group(2), 16))
if m2: ml, mh = min(lo, int(m2.group(1), 16)), max(hi, int(m2.group(2), 16))
cutnotes = []
if not explicit and '--no-cut' not in _flags:   # 2026-11-30: stop at a shared block or a range another file already owns (never for explicit START END)
    _cl, _ch = (int(m_.group(1), 16), int(m_.group(2), 16)) if (m_ := re.search(r'core\s+(0x[0-9a-f]+)-(0x[0-9a-f]+)', fb)) else (lo, hi)
    _short = cls.split('::')[-1].lower()
    own = []                                   # swapped files (tables/split_verified.csv) that are not this class's own parts
    for r in csv.DictReader(open(ROOT + '/tables/split_verified.csv', newline='', encoding='utf-8', errors='replace')):
        if r['text_start'] and _short not in r['file'].lower(): own.append((int(r['text_start'], 16), int(r['text_end'], 16), os.path.basename(r['file'])))
    users = {}
    for m_ in re.finditer(r'vtable users\s+(\S+)\s+(.*)', fb):
        for a in m_.group(2).split(): users.setdefault(int(a, 16), set()).add(m_.group(1))
    shared = sorted(a for a, c in users.items() if len(c) >= 3)          # one function that many classes use: the TaggedClass block
    ends = sorted(int(m_.group(1), 16) for m_ in re.finditer(r'end hint\s+(0x[0-9a-f]+)', fb))
    c = [(a, 'shared block: %d classes use the function at %#x (the type-descriptor/TaggedClass block)' % (len(users[a]), a)) for a in shared if a >= _ch]
    c += [(x, 'end hint: block of type descriptors ends the file at %#x' % x) for x in ends if x >= _ch]
    c += [(a, 'range owned by %s (%#x-%#x, tables/split_verified.csv)' % (n, a, b)) for a, b, n in own if _cl < a < hi]
    c += [(int(r['start'], 16), 'next class run %s starts at %s (tables/split_map.csv)' % (r['tu'][6:][:40], r['start'])) for r in csv.DictReader(open(ROOT + '/tables/split_map.csv', newline='', encoding='utf-8', errors='replace'))
          if r['tu'].startswith('class:') and r['tu'][6:].split('+')[0] != cls and _ch <= int(r['start'], 16) < hi]
    if c and min(c)[0] < hi: lo2 = hi; hi = max(_cl + 1, min(c)[0]); cutnotes.append('range end %#x cut to %#x: %s' % (lo2, hi, min(c)[1]))
    mine = [(int(r['text_start'], 16), int(r['text_end'], 16)) for r in csv.DictReader(open(ROOT + '/tables/split_verified.csv', newline='', encoding='utf-8', errors='replace'))
            if r['text_start'] and _short in r['file'].lower()]     # this class's own swapped parts that touch the range: the file goes on through them
    mine += [(int(r['start'], 16), int(r['end'], 16)) for r in csv.DictReader(open(ROOT + '/tables/split_map.csv', newline='', encoding='utf-8', errors='replace'))
             if re.match(r'class:' + re.escape(cls) + r'(::|\+|$)', r['tu'])]   # its other class-run rows (GuiPhoneList + GuiPhoneList::..+GuiPhoneScrollList)
    for _ in range(len(mine)):
        for a, b in mine:
            if b == lo: lo = a; cutnotes.append('range start extended to %#x over own swapped part ending there' % a)
            elif a == hi and hi == (min(c)[0] if c else hi): hi = b; cutnotes.append('range end extended to %#x over own swapped part starting there' % b)
    c = [(b, 'range owned by %s (%#x-%#x, tables/split_verified.csv)' % (n, a, b)) for a, b, n in own if a <= _cl and lo < b < _ch]
    if c and max(c)[0] > lo: lo2 = lo; lo = max(c)[0]; cutnotes.append('range start %#x raised to %#x: %s' % (lo2, lo, max(c)[1]))
funcs = [r for r in ms if lo <= int(r['addr'], 16) < hi]
if '--dry' in _flags: sys.exit('%s %#x-%#x %d functions%s' % (cls, lo, hi, len(funcs), ' | ' + '; '.join(cutnotes) if cutnotes else ''))
margin = [r for r in ms if ml <= int(r['addr'], 16) < lo or hi <= int(r['addr'], 16) < mh]
rt = list(csv.DictReader(open(ROOT + '/tables/rtti_classes_retail.csv', newline='', encoding='utf-8', errors='replace')))
me = [r for r in rt if r['name'] == cls]; subs = [r for r in rt if (cls + '@') in r['bases']]
o = ['# Brief: %s (retail %#x-%#x, %d functions, %d B; %d unstarted)' % (cls, lo, hi, len(funcs), sum(int(r['size']) for r in funcs),
     sum(1 for r in funcs if r['status'] == 'unstarted')), '',
     'Reconstruction rules: CLAUDE.md; method: PROGRESS_LOG tenth session (E1); a partial file needs its data to end dword-aligned.',
     'Names below that are not `verified` are guesses: mark new names as guesses (confidence) in the recon comment.', '', '## RTTI']
for r in me + subs: o.append('- %s: %s B, bases %s, vtables %s, type descriptor %s' % (r['name'], r['size'], r['bases'], r['vtables'], r['tpid']))
# 2026-11-30 (cheap list "the class brief prints the ladder"): the class's size/slots per build and its renamed ancestors.
_lad = [l.rstrip('\n').split('\t') for l in open(ROOT + '/tables/ladder_lineage.tsv')][1:] if os.path.exists(ROOT + '/tables/ladder_lineage.tsv') else []
_lad = [l for l in _lad if len(l) > 2 and cls in (l[1], l[2])]
o += ['', '## Ladder (scripts/class_history.py; tables/ladder_lineage.tsv: a renamed ancestor in an older build is where to look when the retail form is stuck)', '```',
      run('scripts/class_history.py', cls).rstrip()]
o += ['%s: %s (%s) -> %s (%s)' % (l[0], l[1], l[3], l[2], l[4]) for l in _lad] or ['no row in ladder_lineage.tsv (27 renames, 0064 -> 0147 only)']
o += ['tables/ladder_strings_absent.tsv: not built (strings naming the class in older builds only are not listed here)', '```']
_sfn = [cls] + [b.split('@')[0] for r in me for b in r['bases'].split(';') if b]
_sf = [r for r in csv.DictReader(open(ROOT + '/tables/script_fields_retail.csv', newline='')) if r['class'] in _sfn] if os.path.exists(ROOT + '/tables/script_fields_retail.csv') else []
if _sf:   # 2026-11-29: retail registers these names by offset (1999 field names: use them, not stand-ins; memory data-cs-field-names)
    o += ['', '## Script field names (retail registerData, tables/script_fields_retail.csv: the 1999 names of these offsets)', '```']
    o += ['%-16s +%-6s %-24s %s x%s' % (r['class'], r['offset'][2:], r['field'], r['type'], r['count']) for r in sorted(_sf, key=lambda r: (r['class'], int(r['offset'], 16)))]
    o += ['```']
o += ['', '## File extent (evidence from scripts/file_bounds.py: a lower-bound hint, not the file; decide the bounds before writing)',
      'This brief\'s range: %#x-%#x. %s' % (lo, hi, ('Cut: ' + '; '.join(cutnotes)) if cutnotes else ('explicit START END, not cut' if explicit else 'no cut (no shared block or foreign file in the way)')), '```', fb.rstrip(), '```',
      'Functions between this brief\'s range and `may reach` (not decompiled here; `scripts/gfn.py data/ghidra_export_retail 0xADDR`):', '```']
o += ['%s %5s %-10s %s' % (r['addr'], r['size'], r['status'], r['name']) for r in margin] + ['```']
o += ['', '## Vtable', '```', run('scripts/class_vtable.py', cls), '```', '', '## Functions in the range (strings, callees)', '```',
      run('scripts/blockmap.py', hex(lo), hex(hi)), '```', '', '## Status rows', '```']
o += ['%s %5s %-10s %s' % (r['addr'], r['size'], r['status'], r['name']) for r in funcs] + ['```', '']
def _in(x):
    try: return lo <= int(x, 16) < hi
    except (TypeError, ValueError): return False
def _rows(name): return list(csv.DictReader(open(ROOT + '/tables/%s.csv' % name))) if os.path.exists(ROOT + '/tables/%s.csv' % name) else []
usage = {r['name']: r for r in _rows('cs_command_reference_retail')}
cmds = [r for r in _rows('command_handlers_retail') if _in(r['dispatcher_retail']) or _in(r['case_addr_retail'])]
flds = [r for r in _rows('definition_fields_retail') if _in(r['case_addr_retail'])]
cans = [r for r in _rows('code_analysis_names_retail') if _in(r['addr_retail'])]
if cmds or flds or cans:   # scripting project's tables at retail addresses (retail_tables.py); added 2026-11-20
    o += ['## Script evidence (scripting project tables at retail addresses: command_handlers / cs_command_reference / definition_fields / code_analysis_names)', '```']
    o += ['cmd %s id %s (1.004 id %s) dispatcher %s case %s  %s' % (r['plugin'], r.get('command_id_retail') or 'not in 1.000', r['command_id'], r['dispatcher_retail'], r['case_addr_retail'] or '?',
          (usage.get(r['command'], {}).get('usage_text_in_exe') or r['command'])[:150]) for r in cmds]
    o += ['field %s argv %s -> %s+%s %s %s' % (r['command'], r['argv_index'], r['base'], r['offset'], r['store_type'], r['column_name']) for r in flds]
    o += ['name %s %s (%s): %s' % (r['addr_retail'], r['name'], r['confidence'], r['evidence'][:120]) for r in cans] + ['```', '']
names = {r['command'].lower() for r in cmds if r['command']}   # what the running game showed for these commands (2026-11-22): the lab's
if names:                                                      # facts and the 1.000 sweep, so behaviour is not worked out a second time
    lab = [r for r in _rows('from_lab_engine_facts') if r['command'].strip().lower() in names]
    lab.sort(key=lambda r: ('1.000' not in r['exe_version'], r['command'].lower()))
    odd = [r for r in (_rows('from_lab_command_sweep') or _rows('from_scripting_command_sweep')) if r['name'].lower() in names and '1.000' in r['exe_version'] and r['answer'] not in ('usage', 'ran', 'not called')]
    seen = {}; pick = [r for r in lab if seen.setdefault(r['command'].lower(), []).append(1) or len(seen[r['command'].lower()]) <= 3][:36]
    if pick or odd:
        o += ['## Game evidence (the lab\'s runs: tables/from_lab_engine_facts.csv, at most 3 per command; 1.000 sweep answers unknown, crash or hung)',
              'Evidence of behaviour, not of code: a finding on 1.003r may differ in 1.000 (the exe version is on each line).', '```']
        o += ['lab %s [%s, %s]: %s' % (r['command'].strip(), r['result'], r['exe_version'], r['statement'][:170]) for r in pick]
        o += ['sweep %s [%s, %s]: %s' % (r['name'], r['answer'], r['mode'], r['console_text'][:110]) for r in odd[:30]] + ['```', '']
tw = {}                    # twin code (2026-11-20): the LAST row per address of recon/twins/results.csv; SAME-SHAPE = reusable code
if os.path.exists(ROOT + '/recon/twins/results.csv'):
    for r in csv.DictReader(open(ROOT + '/recon/twins/results.csv')): tw[r['addr']] = r
tws = sorted((a, r) for a, r in tw.items() if r['verdict'] == 'SAME-SHAPE' and _in(a))
if tws:
    o += ['## Twin code (functions of this range already written by a twin job: copy them, do not rewrite)',
          'Source: recon/twins/<job>.cpp (left1 also recon/twins/left1_left1_j0*.cpp), search the address or the name. A twin is same-shape',
          'only: check its call names with `.venv/bin/python -I scripts/twin_calls.py 0xADDR SIZE` (callees in swapped files need their real',
          'mangled names) and its member offsets against this class.', '```']
    o += ['%s %-7s %s' % (a, r['job'], r['guessed_name']) for a, r in tws] + ['```', '']
bases = [b.split('@')[0] for r in me for b in r['bases'].split(';') if b]
o.append('## Tribes declarations of the bases')
for b in bases:
    short = b.split('::')[-1]
    hits = subprocess.run(['grep', '-rlE', r'(class|struct)\s+(DLLAPI\s+)?%s\b[^;]*$' % re.escape(short), 'tribes/darkstar', 'tribes/program',
                           '--include=*.h'], cwd=ROOT, capture_output=True, text=True).stdout.split()
    o.append('- %s: %s' % (b, ', '.join(hits[:4]) or 'not in Tribes'))
import tribes_relatives as _tr   # 2026-11-23: the class itself in Tribes, under any namespace (SmackerCtrl was FearGui::SmackerCtrl)
o += ['', '## Tribes relatives (scripts/tribes_relatives.py: the class name and the range\'s strings in tribes/; READ the top files before writing:',
      'a hit on the class name or on several distinct strings means a Tribes file to back-port from, skill `backport`)', '```']
_rel = _tr.relatives(cls, lo, hi)[0]
o += _rel + ['```']
# 2026-11-25 (owner: our sources are read before a decision): the class and its bases in ALL our sources, recon/include first (the
# Tribes header copies with retail changes; the section above reads tribes/ only)
o += ['', '## Our sources (scripts/sources.py: recon/include and matched recon code, Tribes, forks, Tribes 2, June 1999 debug build; use a',
      'class that is already in recon/include as it is, never a stand-in; run it for every member, callee and signature you decide)', '```']
for w in [cls.split('::')[-1]] + [b_.split('::')[-1] for b_ in dict.fromkeys(bases)]:
    o += [run('scripts/sources.py', w, '-n', '4', '--no-tables'), '']
o += ['```']
# 2026-11-30 (owner; WORK_PACKAGES 4a): what OTHER recon files already declare in this range (stand-in classes, raw-address methods, members)
import known_elsewhere as _ke
o += ['', '## Known elsewhere (scripts/known_elsewhere.py: other recon headers and code that already name an address of this range. A stand-in',
      'class or `mADDR` method here is THIS class under a guessed name: reuse its findings and rename it (placeholder_names.csv), never declare it twice)', '```']
o += _ke.report(lo, hi, own=cls.split('::')[-1], mx=40) + ['```']
o += ['', '## Quirks that apply (scripts/quirk_triggers.py --range: BORLAND_QUIRKS rows whose instruction pattern is in these functions; a hint for the',
      'spelling, per function: C-id, where, what to try. No line for a function = no rule fired, not "no quirk")', '```', run('scripts/quirk_triggers.py', '--range', hex(lo), hex(hi)), '```']
o += ['', '## Ghidra decompilation (retail 1.000, data/ghidra_export_retail)']
for r in funcs:
    o += ['', '### %s %s (%s B)' % (r['addr'], r['name'] or '?', r['size']), '```c', run('scripts/gfn.py', 'data/ghidra_export_retail', r['addr']), '```']
_bd = os.path.abspath(_od) if _od else ROOT + '/work/briefs'
os.makedirs(_bd, exist_ok=True)
path = _bd + '/%s.md' % cls.replace('::', '_')
open(path, 'w').write('\n'.join(o) + '\n')
print('%s: %d functions, %d lines, %d KB' % (os.path.relpath(path, ROOT), len(funcs), len(o), os.path.getsize(path) // 1024))
# 2026-11-30 (review of the 126th session): the lead read 11 KB of the GuiPopUpMenu brief to learn that the queue's "Starsiege-only"
# class was Tribes' fearGuiPopUpMenu.cpp, and the agent read the brief again. The head of the relatives section is the lead's decision
# (a Tribes file there = a back-port, skill `backport`, one matcher): print it, so the brief itself is read by the agent only.
print('Tribes relatives (head of the brief section; a Tribes file with the class = a back-port, not a Starsiege-only run):')
for _l in [x for x in _rel if x.strip()][:6]: print('  ' + _l[:200])

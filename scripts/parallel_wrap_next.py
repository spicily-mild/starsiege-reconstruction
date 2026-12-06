"""Wrap-up of a parallel (multi-agent) run, .claude/skills/parallel-run. Two modes, both from the repo root, BEFORE committing recon/:

  python3 -I scripts/parallel_wrap.py [--notes work/uc] [recon/<lib>/code/X.cpp ...]
      (with file arguments: those files instead of the uncommitted ones)
      Rebuilds every recon .cpp that is new or changed (git status of recon/) into the default work folder and prints one row each:
      exact/total, _TEXT, _DATA, and the swaps line when the file is whole (or a partial file whose bytes occur several times: the
      address of its first function). Candidate lines go to <notes>/candidates.txt: append them to tools/swaps.txt and run
      tools/check_state --full. Then re-checks the member functions the agents' notes files (<notes>/<tag>.txt, lines
      "0xADDR | name | VERDICT") call EQUAL/EXACT: funcdiff at the retail address, raw and -S; those with raw >= 99% and -S 100%
      go to <notes>/functional.txt. The symbol is chosen by name AND size (overloads and same-named functions differ in size).

  python3 -I scripts/parallel_wrap.py --record REPORTS.json DATE [--notes work/uc]
      REPORTS.json = the workflow's result (a list of agent reports, or the task output file that holds it). Saves it as
      recon/notes/parallel_run_<DATE>_reports.json and adds: tables/function_names_recon.csv (functions reported EXACT/EQUAL that
      have no carried name; confidence 40, guesses), tables/differences_1999.csv (difference lines "symbol | 0xaddr | retail |
      tribes"; other formats are counted and left in the reports), tables/functional.csv (from <notes>/functional.txt).
      Rows come from agent reports: review them later (STATUS says so)."""
import concurrent.futures, csv, glob, json, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT); PY = ROOT + '/.venv/bin/python'
M4R = os.environ.get('SS_WORK', 'work/m4').rstrip('/')
argv = sys.argv[1:]
def opt(k, d=None):
    if k in argv: i = argv.index(k); v = argv[i + 1]; del argv[i:i + 2]; return v
    return d
notes = opt('--notes', 'work/uc')

if '--record' in argv:
    i = argv.index('--record'); rep, date = argv[i + 1], argv[i + 2]
    obj = json.load(open(rep, errors='replace'))
    data = obj if isinstance(obj, list) else next(v for v in obj.values() if isinstance(v, list) and v and isinstance(v[0], dict) and 'tag' in v[0])
    os.makedirs('recon/notes', exist_ok=True); json.dump(data, open('recon/notes/parallel_run_%s_reports.json' % date, 'w'), indent=1)
    named = {int(r['addr'], 16): r['best_name'] for r in csv.DictReader(open('tables/function_names_retail.csv'))}
    have = {int(r['addr'], 16) for r in csv.DictReader(open('tables/function_names_recon.csv'))}
    names, diffs, odd = [], [], 0
    for a in data:
        tag = a.get('tag', '?')
        for f in a.get('functions') or []:
            v = (f.get('verdict') or '').upper()
            if not re.fullmatch(r'0x[0-9a-fA-F]{6}', (f.get('addr') or '').strip()) or not v.startswith(('EXACT', 'EQUAL')): continue
            ad = int(f['addr'], 16); nm = re.sub(r'\(.*', '', f.get('name') or '').strip()
            old = named.get(ad, '')
            if not nm or ' ' in nm or ad in have or (old and 'vfunc' not in old and not old.startswith('fire_')): continue
            names.append(['%#x' % ad, nm, 40, 'guess: parallel run %s (agent %s; function byte-equal to retail); reports in recon/notes' % (date, tag)]); have.add(ad)
        for d in a.get('differences') or []:
            p = [x.strip() for x in d.split('|')]
            if len(p) >= 4: diffs.append([tag, p[0], p[1] if p[1].startswith('0x') else '', p[2], p[3], '', 'parallel run %s (agent %s); not reviewed' % (date, tag), '', '', ''])
            else: odd += 1
    with open('tables/function_names_recon.csv', 'a', newline='') as f: csv.writer(f, lineterminator='\n').writerows(names)
    with open('tables/differences_1999.csv', 'a', newline='') as f: csv.writer(f, lineterminator='\n').writerows(diffs)
    n = 0; fp = notes + '/functional.txt'
    if os.path.exists(fp):
        seen = {r['addr'] for r in csv.DictReader(open('tables/functional.csv'))}
        with open('tables/functional.csv', 'a', newline='') as f:
            w = csv.writer(f, lineterminator='\n')
            for l in open(fp):
                if not l.strip(): continue
                ad, path, why = l.strip().split(',', 2)
                if ad not in seen: w.writerow([ad, path, 'byte-equal to retail apart from relocations (%s); not swapped alone' % why, '%s funcdiff' % date]); seen.add(ad); n += 1
    print('%d agent reports saved; names added %d, differences added %d (%d in another format left in the reports), functional rows %d'
          % (len(data), len(names), len(diffs), odd, n))
    print('next: python3 -I scripts/apply_recon_names.py ; tools/ssdiff status --from-relink %s/all.log ; python3 -I scripts/status_update.py' % M4R)
    sys.exit()

st = subprocess.run(['git', '-C', 'recon', 'status', '--short'], capture_output=True, text=True).stdout
files = []
for l in st.splitlines():
    p = l[3:].strip()
    if p.endswith('/'): files += [os.path.relpath(x, 'recon') for x in glob.glob('recon/' + p + '**/*.cpp', recursive=True)]
    elif p.endswith('.cpp'): files.append(p)
if [a for a in argv if a.lower().endswith('.cpp')]: files = [os.path.relpath(a, 'recon') if a.startswith('recon/') else a for a in argv if a.lower().endswith('.cpp')]   # explicit list (e.g. a re-check after the commit)
files = sorted(set(files))
swapped = {m.group(1) for l in open('tools/swaps.txt') if not l.lstrip().startswith('#') for m in [re.search(r'(recon/\S+\.cpp)', l, re.I)] if m}
def one(f):
    path = 'recon/' + f
    out = subprocess.run([PY, '-I', 'scripts/port_file.py', path, '--all'], capture_output=True, text=True).stdout
    if 'COMPILE FAILED' in out:
        return f, 'COMPILE FAILED', '', '', '', ([l for l in out.splitlines() if l.startswith('Error')][:1] or [''])[0][:90]
    m = re.search(r'(\d+) functions, (\d+) EXACT/CALLS', out); n, ex = (m.group(1), m.group(2)) if m else ('?', '?')
    whole = re.search(r'^WHOLE\s+\S+\s+_TEXT\s+([0-9a-f]+)\s+_DATA\s+(\S+)', out, re.M)
    summ = re.search(r'^\S+\s+_TEXT\s+(\S+)\s+_DATA\s+(\S+)\s*$', out, re.M)
    add = re.search(r'add to tools/swaps.txt:\s+(recon/\S+(?: [0-9a-f]+)+)', out)
    text = whole.group(1) if whole else (summ.group(1) if summ else '?'); data = whole.group(2) if whole else (summ.group(2) if summ else '?')
    return f, '%s/%s' % (ex, n), text, data, add.group(1) if add and path not in swapped else '', ''
with concurrent.futures.ThreadPoolExecutor(6) as ex: res = list(ex.map(one, files))
cand = []
print('%-44s %-9s %-8s %-8s %s' % ('file', 'exact', '_TEXT', '_DATA', 'swaps line / error'))
for f, e, t, d, line, err in res:
    print('%-44s %-9s %-8s %-8s %s' % (f, e, t, d, line or err))
    if line: cand.append(line)
os.makedirs(notes, exist_ok=True)
open(notes + '/candidates.txt', 'w').write('\n'.join(cand) + ('\n' if cand else ''))
print('%d files, %d candidate swaps lines -> %s/candidates.txt' % (len(res), len(cand), notes))
size = {int(r['addr'], 16): int(r['size']) for r in csv.DictReader(open('tables/match_status.csv'))}
fun = []
for nf in sorted(glob.glob(notes + '/*.txt')):
    tag = os.path.basename(nf)[:-4]
    src = [f for f in files if f.endswith('_w%s.cpp' % tag)]
    if not src: continue
    obj = '%s/%s.obj' % (M4R, os.path.basename(src[0])[:-4])
    if not os.path.exists(obj): continue
    syms = [(int(m.group(2)), m.group(3)) for m in re.finditer(r'^\s*([0-9a-f]+)\s+(\d+) B\s+(\S+)', subprocess.run([PY, '-I', 'scripts/objdis.py', obj], capture_output=True, text=True).stdout, re.M)]
    for l in open(nf, errors='replace'):
        m = re.match(r'\s*(0x[0-9a-fA-F]+)[\s|]+([^\s|]+)', l)      # address, then the name; whatever verdict the notes claim, the
        if not m or int(m.group(1), 16) not in size: continue       # funcdiff below is the check (agents write the rest freely)
        a = int(m.group(1), 16); name = re.sub(r'\(.*', '', m.group(2)).split('::')[-1].strip()
        if not name: continue
        c_ = sorted((abs(sz - size[a]), sym) for sz, sym in syms if '@%s$' % name in sym or sym.endswith('@' + name))
        if not c_: print('  %s %#x %-28s no symbol with that name in %s' % (tag, a, name[:28], obj)); continue
        sims = []
        for o_ in ([], ['-S']):
            o = subprocess.run([PY, '-I', 'scripts/funcdiff.py', obj, c_[0][1], '%#x' % a, str(size[a])] + o_, capture_output=True, text=True).stdout
            s = re.search(r'similarity ([\d.]+)%', o); sims.append(float(s.group(1)) if s else (100.0 if 'identical' in o else -1))
        ok = sims[1] == 100.0 and sims[0] >= 99.0
        print('  %s %#x %-28s raw %5.1f%%  -S %5.1f%%  %s' % (tag, a, name[:28], sims[0], sims[1], 'ok' if ok else 'NOT CONFIRMED'))
        if ok: fun.append('%#x,recon/%s,%s raw %.1f%% -S 100%%' % (a, src[0], name, sims[0]))
open(notes + '/functional.txt', 'w').write('\n'.join(fun) + ('\n' if fun else ''))
print('%d member functions confirmed equal (raw >= 99%%, -S 100%%) -> %s/functional.txt' % (len(fun), notes))

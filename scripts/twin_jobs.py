"""Job files for cheap agents (twin matching): one markdown file per class run in work/twins/jobs/, listing each unstarted function that
has a BSim near-twin already reconstructed (scripts/sibling_finder.py --csv), with the twin's recon source pasted in, the target's Ghidra
decompilation, and the one command to test it (scripts/try_func.py). The agent writes work/twins/<job>/code/<job>.cpp; it does NOT touch
recon/ or tools/swaps.txt (integration is a later, stronger pass). Results go to work/twins/results.csv (one line per function).
usage: .venv/bin/python -I scripts/twin_jobs.py SIBLINGS_CSV [--min 0.99] [--class SUBSTR] [--bundle 20] [--max-jobs N]   -> prints the job list"""
import bisect, csv, os, re, subprocess, sys, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT)
arg = lambda k, d: sys.argv[sys.argv.index(k) + 1] if k in sys.argv else d
MIN = float(arg('--min', '0.99')); CL = arg('--class', ''); MAXJ = int(arg('--max-jobs', '1000'))
PY = ROOT + '/.venv/bin/python'
# swapped files: text base -> (obj, recon source)
src_of = {}
for l in open('tools/swaps.txt'):
    if l.startswith('#'): continue
    t = l.split()
    if len(t) >= 2 and t[0].startswith('recon/'): src_of[os.path.basename(t[0]).rsplit('.', 1)[0]] = t[0]
sw = []
for l in open('work/m4/all.swaps'):
    m = re.match(r'(\S+)\.obj _TEXT=([0-9a-fA-F]+)', l)
    if m: sw.append((int(m.group(2), 16), m.group(1) + '.obj', src_of.get(os.path.basename(m.group(1)))))
sw.sort(); bases = [s[0] for s in sw]; symcache = {}
def syms(obj):
    if obj not in symcache:
        out = subprocess.run([PY, '-I', 'scripts/objdis.py', obj, '--head', '0'], capture_output=True, text=True, errors='replace').stdout
        symcache[obj] = {int(t[0], 16): t[3] for t in (l.split() for l in out.splitlines()) if len(t) > 3 and t[2] == 'B' and re.fullmatch(r'[0-9a-f]+', t[0])}
    return symcache[obj]
def twin_source(addr):
    i = bisect.bisect_right(bases, addr) - 1
    if i < 0: return None, None, None
    base, obj, src = sw[i]; s = syms(obj).get(addr - base)
    if not s or not src or not os.path.exists(src): return s, src, None
    parts = s.lstrip('@').split('$')[0].split('@'); meth = parts[-1]; cls = parts[-2] if len(parts) > 1 else ''
    meth = {'bctr': cls, 'bdtr': '~' + cls}.get(meth.lstrip('$'), meth)
    text = open(src, errors='replace').read()
    m = re.search(r'(^[^\n;{}]*\b%s\s*\([^;{]*?\)[^;{]*\{)' % (re.escape(cls) + r'\s*::\s*' + re.escape(meth) if cls else re.escape(meth)), text, re.M)
    if not m: return s, src, None
    k = m.end(); depth = 1
    while k < len(text) and depth: depth += {'{': 1, '}': -1}.get(text[k], 0); k += 1
    return s, src, text[m.start():k]
rows = [r for r in csv.DictReader(open(sys.argv[1])) if float(r['similarity']) >= MIN and CL in r['tu']]
tmpl = [r for r in rows if 'TaggedClass' in r['tu'] or '<' in r['tu']]   # template instances (IMPLEMENT_PERSISTENT_TAG's create): they come
rows = [r for r in rows if r not in tmpl]                                    # with the file that declares the class; no agent work
print('%d template instances skipped (%d B): they come with their file' % (len(tmpl), sum(int(r['size']) for r in tmpl)))
BUN = int(arg('--bundle', '20'))                                        # class runs are packed into jobs of about BUN functions
by = collections.defaultdict(list)
for r in rows: by[r['tu']].append(r)
jobs = {}; cur = []; k = 0
for tu, rr in sorted(by.items(), key=lambda x: -sum(int(r['size']) for r in x[1])):
    cur += rr
    if len(cur) >= BUN: k += 1; jobs['job%02d:%s' % (k, tu)] = cur; cur = []
if cur: k += 1; jobs['job%02d:%s' % (k, 'rest')] = cur
os.makedirs('work/twins/jobs', exist_ok=True); made = 0
for tu, rr in list(jobs.items())[:MAXJ]:
    name = tu.split(':')[0]
    o = ['# Twin job %s (%s): %d functions, %d B' % (name, tu, len(rr), sum(int(r['size']) for r in rr)), '',
         'Goal: for each target below, write C++ in `work/twins/%s/code/%s.cpp` that compiles to the same code as retail.' % (name, name),
         'Each target has a twin that is already reconstructed (BSim similarity given): copy the twin, then change class, names and',
         'offsets to what the target decompilation shows. Declare only what you need (a minimal class with the members at the right',
         'offsets is fine: pad with `char _pad[N];`). Use `__fastcall` free functions or class methods as the twin does.',
         'Test ONE function: `.venv/bin/python -I scripts/try_func.py work/twins/%s/code/%s.cpp SYMBOL-SUBSTRING 0xADDR SIZE`' % (name, name),
         '(SAME-SHAPE = done; DIFF or SAME-INSTRUCTIONS = not done: read the first hunk, or the line that names the differing jumps, and fix; at most 4 tries per function, then move on).',
         'Rules: never edit recon/, tools/ or docs/; no inline asm or __emit__; names you invent are guesses.',
         'When done, append one line per target to work/twins/results.csv: `addr,job,verdict,tries,similarity,guessed_name`.', '']
    for r in rr:
        s, src, body = twin_source(int(r['twin_addr'], 16))
        gd = subprocess.run([PY, '-I', 'scripts/gfn.py', 'data/ghidra_export_retail', r['addr']], capture_output=True, text=True, errors='replace').stdout.strip()
        o += ['## target %s (%s B), twin %s %s (similarity %s)' % (r['addr'], r['size'], r['twin_addr'], r['twin_name'] or s or '?', r['similarity']),
              'Twin source (%s, symbol %s):' % (src or 'not found', s or '?'), '```cpp', (body or '(not found: read the source file above)')[:2500], '```',
              'Target decompilation (Ghidra, retail 1.000):', '```c', gd[:2500], '```', '']
    open('work/twins/jobs/%s.md' % name, 'w').write('\n'.join(o) + '\n'); made += 1
    nb = sum(1 for r in rr if twin_source(int(r['twin_addr'], 16))[2])
    print('%-42s %3d functions %6d B  twin source found for %d' % (name, len(rr), sum(int(r['size']) for r in rr), nb))
print('%d job files in work/twins/jobs/' % made)

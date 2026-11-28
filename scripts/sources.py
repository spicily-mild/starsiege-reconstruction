"""sources.py - every source we hold, side by side, for a name: the FIRST step of a decision, not a check of a guess (owner, 2026-11-25:
"it needs to be part of your decision making process, not only checked when you have a guess").

usage (repo root): python3 -I scripts/sources.py WORD [WORD ...] [-n N] [--no-pdb] [--no-tables]
  WORD   a class, member, function or file name (whole word, case-sensitive; several WORDs: lines that hold the first, ranked by the rest)
  -n N   lines shown per source (default 6); every source says how many it leaves out

Sources, in this order (primary first):
  recon/   our own headers (recon/include, the private copies of Tribes headers with retail changes) and recon code: every folder of
           recon/ (not tools_*/notes; until 2026-11-28 only six of the seventeen were searched)
  tribes/  the TribesRebirth tree (darkstar + program): the main reference for developer intent
  forks    re-created Tribes game headers (data/tribes_forks: AlexHuck, dwayneyuen; "highly informed" names) and the Tribes 2 engine
           headers (data/tribes2_engine)
  msvc1999 Dynamix's June 1999 MSVC debug build (data/tribes_initial_80988cf): decorated names holding WORD (scripts/probes/msvc1999_check.py names)
  tables   the retail tables (scripts/retail_lookup.py): names, blockers, differences
  script fields (first, only when WORD is one of the nine script-filled classes or one of their fields; 2026-11-28): the member
           names retail itself registers by offset (scripts/script_fields.py). A name search cannot find "the member at +0x0c";
           this can. Read it before naming a member of ScanXEntry, EncyclopediaEntry, MissionBrief*, DropPoint, Pilot, Campaign,
           TrainingMission or IRCChannel.
Lines are ranked: declarations and definitions (class/struct WORD, WORD(...) with a body or ';', a member WORD;) before uses.
Use it BEFORE writing a stand-in class, a cast, a raw offset access, a header change request or a guessed name: two workarounds of
2026-11-24 (W-007 ThreadView, W-017 ScrollCtrl_dc) copied what recon/include and the Tribes headers already had.

Gate (2026-11-25, known truths from the workarounds resolved that day and the ones before; `--gate`): the file that settled each case
must be in the lines shown with the default -n 6. Score: --gate prints it; 4 of 6 in round 1 (base virtual and a class named only in the file name ranked low), 6 of 6 in round 2."""
import os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'scripts'))
# every folder of recon/ (2026-11-28: the list was written by hand and named two folders that do not exist, darkstar and ts; ten that do
# were never searched: common, console, core, interior, landscape, ml, simobjects, ted, ts3, window, twins: 267 source files)
_RECON = ['recon/include'] + sorted('recon/' + d for d in (os.listdir(os.path.join(ROOT, 'recon')) if os.path.isdir(os.path.join(ROOT, 'recon')) else [])
                                    if d not in ('include', 'notes') and not d.startswith('.') and os.path.isdir(os.path.join(ROOT, 'recon', d)))
SRC = [('recon', _RECON),
       ('tribes', ['tribes/darkstar', 'tribes/program']),
       ('forks', ['data/tribes_forks', 'data/tribes2_engine'])]
EXT = ('.h', '.hpp', '.inl', '.cpp', '.c', '.asm')

def grep(word, dirs):
    dirs = [os.path.join(ROOT, d) for d in dirs if os.path.isdir(os.path.join(ROOT, d))]
    if not dirs: return []
    r = subprocess.run(['grep', '-rnwI', '--', word] + dirs, capture_output=True, text=True, errors='replace')
    out = []
    for l in r.stdout.splitlines():
        p, _, rest = l.partition(':'); ln, _, txt = rest.partition(':')
        rp = os.path.relpath(p, ROOT)
        if not rp.lower().endswith(EXT) or '/tools_' in rp or '/notes/' in rp: continue
        out.append((rp, ln, txt.strip()))
    return out

def rank(word, extra, hit):
    p, ln, t = hit; w = re.escape(word); s = 0
    if re.search(r'\b(class|struct|union|enum|typedef|namespace)\s+(DLLAPI\s+)?' + w + r'\b', t): s += 8
    if re.search(r'\b' + w + r'\s*\([^;]*\)\s*(const\s*)?(;|\{|$)', t) and not t.startswith(('//', '*')): s += 5
    if re.search(r'::' + w + r'\s*\(', t): s += 4
    if re.search(r'\b' + w + r'\s*(;|\[|=|:)', t) and not re.search(r'[.>]' + w, t): s += 3
    if t.startswith(('//', '/*', '*')): s -= 2
    if re.match(r'(class|struct)\s+(DLLAPI\s+)?' + w + r'\s*;', t): s -= 9          # a forward declaration
    if p.endswith(('.h', '.hpp', '.inl')): s += 2
    if p.startswith('recon/include'): s += 1
    if re.search(r'\bvirtual\b', t): s += 2
    s += 3 * sum(1 for e in extra if re.search(r'\b' + re.escape(e) + r'\b', t) or e.lower() in os.path.basename(p).lower())
    return -s

def show(name, hits, n, word, extra):
    hits.sort(key=lambda h: (rank(word, extra, h), h[0], int(h[1]) if h[1].isdigit() else 0))
    files = len({h[0] for h in hits})
    print('== %s: %d lines in %d files%s' % (name, len(hits), files, '' if len(hits) <= n else ' (%d shown; -n for more)' % n))
    for p, ln, t in hits[:n]: print('   %s:%s  %s' % (p, ln, t[:150]))
    return hits[:n]

def run(words, n=6, pdb=True, tables=True, quiet=False):
    word, extra = words[0], words[1:]
    shown = {}
    try:        # the by-offset source (2026-11-28): retail registers the script-filled classes' fields by name, type and offset
        import script_fields
        sf = script_fields.lookup(words, loose=True)
    except Exception as e:
        sf = []; print('== script fields: not read (%s)' % e)
    if sf:
        print('== script fields (retail registerData: the 1999 member NAME at this OFFSET; scripts/script_fields.py): %d rows%s'
              % (len(sf), '' if len(sf) <= 2 * n else ' (%d shown; script_fields.py %s for all, --check compares our header)' % (2 * n, word)))
        for r in sf[:2 * n]: print('   %-20s +%-6s %-24s %s' % (r['class'], r['offset'], r['field'], r['type']))
    for name, dirs in SRC:
        shown[name] = show(name, grep(word, dirs), n, word, extra)
    if pdb:
        r = subprocess.run([sys.executable, '-I', os.path.join(ROOT, 'scripts/probes/msvc1999_check.py'), 'names', 'data/tribes_initial_80988cf'] + words,
                           capture_output=True, text=True, cwd=ROOT, errors='replace')
        lines = [l for l in r.stdout.splitlines() if l.strip()]
        print('== msvc1999 (June 1999 debug build, decorated names holding %s): %d lines%s' % (' '.join(words), len(lines), '' if len(lines) <= n else ' (%d shown)' % n))
        for l in lines[:n]: print('   ' + l[:170])
        if r.returncode: print('   (reader exit %d: %s)' % (r.returncode, r.stderr.strip()[-200:]))
    if tables:
        r = subprocess.run([sys.executable, '-I', os.path.join(ROOT, 'scripts/retail_lookup.py'), word], capture_output=True, text=True, cwd=ROOT, errors='replace')
        lines = [l for l in r.stdout.splitlines() if l.strip()]
        print('== tables (retail_lookup.py %s): %d lines%s' % (word, len(lines), '' if len(lines) <= 2 * n else ' (%d shown)' % (2 * n)))
        for l in lines[:2 * n]: print('   ' + l[:170])
    return shown

GATE = [  # (words, the file that settled the case, why)
    (['setTimeScale'], 'tribes/darkstar/Ts3/Inc/ts_shapeInst.h', 'W-007: the inline setter existed'),
    (['scrollTo', 'ScrollCtrl'], 'recon/include/simGuiScrollCtrl.h', 'W-017: the real ScrollCtrl was in recon/include'),
    (['deleteNotifyList'], 'tribes/darkstar/Sim/inc/simBase.h', 'W-006: the private member'),
    (['thumbAnchorPos'], 'recon/include/simGuiScrollCtrl.h', 'W-005: the member type'),
    (['scroll_Line_V'], 'recon/include/simGuiCtrl.h', 'W-005: the virtual'),
    (['fTranslucentZTest'], 'recon/include/ts_shapeInst.h', 'a retail member added in a recon header copy'),
]

if __name__ == '__main__':
    a = sys.argv[1:]
    if not a or a[0] in ('-h', '--help'): print(__doc__); sys.exit(0)
    if a[0] == '--gate':
        ok = 0
        for words, f, why in GATE:
            import io, contextlib
            buf = io.StringIO()
            with contextlib.redirect_stdout(buf): shown = run(words, pdb=False, tables=False)
            hit = any(h[0] == f for v in shown.values() for h in v)
            ok += hit; print('%-4s %-28s %-45s %s' % ('OK' if hit else 'MISS', ' '.join(words), f, why))
        print('gate: %d of %d' % (ok, len(GATE))); sys.exit(0 if ok == len(GATE) else 1)
    n = 6
    if '-n' in a: i = a.index('-n'); n = int(a[i + 1]); del a[i:i + 2]
    pdb = '--no-pdb' not in a; tables = '--no-tables' not in a
    words = [w for w in a if not w.startswith('--')]
    run(words, n, pdb, tables)

"""outside_package.py - build the package of outside runs (docs/OUTSIDE_RUNS.md): a folder that the owner pushes to a PRIVATE,
invite-only repository; contributors bring their own Starsiege 1.000 exe and Borland C++ 5.02 and send work back for confirmation.

usage (repo root): python3 -I scripts/outside_package.py [--out DIR] [--runs OR-001,OR-002,...] [--no-git] [--update]
       python3 -I scripts/outside_package.py --selftest          the refusal rules against planted files (the gate below)
  --out DIR   the package folder (default: ../starsiege_outside, beside the repo); it must not exist yet, and it may not lie inside
              this repo, recon/, work/, data/ or the exchange
  --runs      only these rows of tables/outside_runs.csv (default: every row whose state is packaged or claimed, plus EXAMPLE)
  --no-git    leave out the git init and the one commit (made with the neutral identity `Starsiege reconstruction <noreply@invalid>`)
  --update    the package folder exists and has a history (the owner pushed it, returns were merged, `git pull` was run there first):
              write only the files that differ and add ONE commit on top (same neutral identity, time zone UTC). A file that a commit
              by anyone else changed (a merged return) is KEPT and listed; nothing is ever deleted (files no longer built are listed).
              A fresh build after a push would have a new first commit and could not be pushed: use --update from then on.
Inputs: outside/MANIFEST (template files: `SRC DEST` per line, a trailing / copies a folder), tables/outside_runs.csv (one row per
run), outside/runs/<id>/CARD.md (written by hand) and hints.json (goal, range, names of functions without a recon file).
Per run it writes runs/<id>/CARD.md, runs/<id>/functions.json (made here: retail address, extent, symbol, guessed name and
confidence, the verdict at packaging) and, for a stuck function or the example, runs/<id>/code/<file>.cpp (the current recon file).
A back-port gets no source: the card names the file of the contributor's own Tribes clone to start from.
REFUSED (printed, never copied): any source under data/, work/ or tribes/ or outside this repo; .exe .dll .obj .lib .pdb .ilk .res
.bin; a file with a NUL byte; a file with a disassembly-listing line (an address, then an instruction with its operand: the bare
form, objdump, Ghidra, IDA, behind a comment mark; ONE definition, outside/tools/check_clean.py, which contributors run too) or a
hex dump (16 or more byte pairs in a row); a file holding the owner's e-mail or name (read from `git config` at run time), the part
of an e-mail before the @, the home folder path, or a string of the local git config key `outside.forbid` (an account e-mail that
is not the git one: `git config --local --add outside.forbid STRING`; .git/config is never committed or packaged). The finished
folder is scanned again as a whole (a symbolic link is refused there), and every copy is read back from disk and compared by
sha256 with its source (this PC flips bits). README.md's table of runs is made here from tables/outside_runs.csv and the cards'
title lines (between the runs:begin/end marks). Commits: the neutral identity, time zone UTC.
Gate (2026-11-28). Round 1 (the agent that wrote it): --selftest, 11 planted files, 11 refused, a clean header accepted. Round 2
(the lead's recheck): the listing rule knew only the bare form and let objdump, Ghidra, IDA and comment-prefixed listings through;
with the wider rule --selftest plants 16 (the 11, the four listing forms, a bare login name): 16 of 16 refused, the clean header
(with `// 0xA and 0xB` prose) accepted; 0 false hits on recon's 1,272 sources. --update on a scratch copy of the package, 4 cases:
unchanged ("nothing to update") / a contributor's commit on a run file plus an older text of a card (run file KEPT, card
rewritten, one commit on top by the neutral identity in UTC) / an untracked file (refused) / a fresh build onto the existing
folder (refused): 4 of 4."""
import csv, hashlib, json, os, re, shutil, subprocess, sys, tempfile
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TPL = ROOT + '/outside'
PY = ROOT + '/.venv/bin/python'
BAD_EXT = ('.exe', '.dll', '.obj', '.lib', '.pdb', '.ilk', '.res', '.bin')
sys.dont_write_bytecode = True                                         # no __pycache__ in outside/tools (it would be walked as a template)
sys.path.insert(0, TPL + '/tools')
import check_clean as _cc                                              # ONE definition of the listing and hex-dump rules: the package's
LISTING, HEXDUMP = _cc.LISTING, _cc.HEXDUMP                            # own check (outside/tools/check_clean.py), used in both directions
NEUTRAL = ('Starsiege reconstruction', 'noreply@invalid')

def identity():
    """the owner's e-mail and name from git config (read here, never stored), the home folder path, and every value of the LOCAL git
    config key `outside.forbid` (other strings that must not leave: an account e-mail that is not the git one, a login name; set with
    `git config --local --add outside.forbid STRING`, kept in .git/config, which is never committed or packaged)"""
    g = lambda *k: subprocess.run(['git', '-C', ROOT, 'config'] + list(k), capture_output=True, text=True).stdout.strip()
    out = [g('user.email'), g('user.name'), os.path.expanduser('~')] + g('--get-all', 'outside.forbid').splitlines()
    out += [x.split('@')[0] for x in out if '@' in x]                  # the part before the @ alone, too
    return sorted({x.strip().encode().lower() for x in out if x and len(x.strip()) > 3})

def refuse(relpath, data, ident):
    """-> list of reasons (empty = may be copied). relpath: the source relative to the repo root (None = outside the repo)."""
    why = []
    if relpath is None or relpath.startswith('..'): why.append('outside the repository')
    else:
        top = relpath.replace('\\', '/').split('/')[0]
        if top in ('data', 'work', 'tribes'): why.append('under %s/' % top)
    if relpath and relpath.lower().endswith(BAD_EXT): why.append('file type %s' % os.path.splitext(relpath)[1])
    if b'\0' in data: why.append('binary (NUL byte)')
    if LISTING.search(data): why.append('disassembly-listing line: %r' % LISTING.search(data).group(0)[:40])
    if HEXDUMP.search(data): why.append('hex dump')
    low = data.lower()
    if any(x in low for x in ident): why.append('owner identity (git e-mail, git name or home folder path)')
    return why

def sha(b): return hashlib.sha256(b).hexdigest()

def selftest():
    fake = [b'someone@example.invalid', b'first last', b'/home/someone', b'someone']
    cases = [('data/builds/x.h', b'int a;\n'), ('work/x.h', b'int a;\n'), ('tribes/darkstar/Core/inc/x.h', b'int a;\n'),
             (None, b'int a;\n'), ('recon/x.exe', b'MZ'), ('recon/x.obj', b'\x80'), ('recon/include/n.h', b'int a;\0\n'),
             ('recon/include/l.h', b'// x\n  4be580  mov eax, ebx\n'),
             ('recon/include/d.h', b'// ' + b' '.join(b'%02x' % i for i in range(20)) + b'\n'),
             ('recon/include/e.h', b'// by Someone@Example.invalid\n'), ('recon/include/m.h', b'// First Last wrote this\n'),
             ('recon/include/o.h', b'  556b4c:\t8b d8                \tmov    ebx,eax\n'),          # objdump
             ('recon/include/g.h', b'        004be558 53              PUSH       EBX\n'),             # Ghidra
             ('recon/include/i.h', b'.text:004BE55D                 call    sub_5C0924\n'),           # IDA
             ('recon/include/c.h', b'// 556b4c  mov ebx, eax\n// 556b4e  push esi\n'),               # behind a comment mark
             ('recon/include/u.h', b'// login someone was here\n')]                                   # the part before the @
    ok = sum(bool(refuse(p, d, fake)) for p, d in cases)
    clean = not refuse('recon/include/c.h', b'class A { int x; };   // +0x4 (GUESS 0.3): retail 0x4be580 mov [eax+4]\n'
                       b'// 0x464974 and 0x464b60 are the callers; 0x4be62c call of loadByTag differs\n', fake)
    for p, d in cases: print('%-32s %s' % (p, refuse(p, d, fake) or 'ACCEPTED (wrong)'))
    print('selftest: %d of %d refused; clean header %s' % (ok, len(cases), 'accepted' if clean else 'REFUSED (wrong)'))
    return ok == len(cases) and clean

# ------------------------------------------------------------------------------------------------ functions.json
def names_table():
    return {int(r['addr'], 16): r for r in csv.DictReader(open(ROOT + '/tables/function_names_retail.csv'))}

def recon_functions(src, rid):
    """Compile the recon file as the pipeline does, place its functions with tu_report.py, and give each its retail extent the way
    tu_report judges it (up to the next placed function of the file; the last one: its retail table size)."""
    sys.path.insert(0, ROOT + '/scripts'); import calibrate as c
    out = ROOT + '/work/outside_m4/pkg_%s' % rid
    if os.path.isdir(out): shutil.rmtree(out)
    obj = c.compile_at(os.path.join(ROOT, src), out, c.BASE)
    if not obj: sys.exit('%s: does not compile (%s)' % (src, out))
    name = os.path.basename(src)[:-4]
    rep = subprocess.run([PY, ROOT + '/scripts/tu_report.py', out, '--file', name], capture_output=True, text=True, cwd=ROOT).stdout.splitlines()
    rows = [l for l in rep[1:] if re.search(r'\s(EXACT|CALLS|DIFF|UNPLACED)\s', l)]
    pubs, segs, fix, segn = c.parse_omf(obj)
    syms, clen = [], {}                                                # publics in source order; compiled length as tu_report strips it
    for si, sn in segn.items():
        if sn != '_TEXT': continue
        lst = sorted((o, n) for n, (s, o) in pubs.items() if s == si)
        for k, (o, n) in enumerate(lst):
            end = lst[k + 1][0] if k + 1 < len(lst) else len(segs[si]); cb = bytearray(segs[si][o:end])
            while cb and cb[-1] in (0xCC, 0x90, 0) and o + len(cb) - 1 not in fix[si]: cb.pop()
            syms.append(n); clen[n] = len(cb)
    if len(syms) != len(rows): sys.exit('%s: %d publics but %d tu_report rows' % (src, len(syms), len(rows)))
    fs = []
    for sym, l in zip(syms, rows):
        p = l.split()
        if not sym.startswith(p[0]): sys.exit('%s: row order differs (%s vs %s)' % (src, sym, p[0]))
        verdict = next(v for v in ('EXACT', 'CALLS', 'DIFF', 'UNPLACED') if ' %s ' % v in l)
        fs.append(dict(symbol=sym, addr=None if p[1] == '-' else int(p[1], 16), how=p[2] if p[1] != '-' else '', verdict=verdict))
    sizes = c.retail_sizes()
    for k, f in enumerate(fs):
        if f['addr'] is None: continue
        nxt = fs[k + 1]['addr'] if k + 1 < len(fs) else None
        if nxt and 0 < nxt - f['addr'] < 0x10000: f['size'] = nxt - f['addr']
        elif f['verdict'] in ('EXACT', 'CALLS'): f['size'] = (clen[f['symbol']] + 3) & ~3   # the extent tu_report found exact (the last
        else: f['size'] = sizes.get(f['addr'], 0)                     # function: retail's table size can run into the next file)
    return [f for f in fs if f['addr'] is not None], [f['symbol'] for f in fs if f['addr'] is None]

def functions_json(row, hints):
    nt = names_table(); entries = []
    hf = {int(a, 16): v for a, v in hints.get('functions', {}).items()}
    if row['kind'] in ('stuck-function', 'example'):
        fs, unplaced = recon_functions(row['recon_file'], row['id'])
        for f in fs:
            n = nt.get(f['addr'], {})
            e = dict(addr='%#x' % f['addr'], size=f['size'], symbol=f['symbol'], kind='function',
                     name=n.get('best_name', ''), confidence=n.get('confidence', ''), packaged_verdict=f['verdict'])
            e.update(hf.get(f['addr'], {})); entries.append(e)
        lo = min(int(e['addr'], 16) for e in entries); hi = max(int(e['addr'], 16) + e['size'] for e in entries)
        if unplaced: hints.setdefault('notes', []).append('compiled functions without a retail address at packaging: %s' % ', '.join(unplaced))
    else:
        sys.path.insert(0, ROOT + '/scripts'); import calibrate as c
        lo, hi = (int(x, 16) for x in hints['range'].split('-'))
        sizes = c.retail_sizes()
        for a in sorted(x for x in sizes if lo <= x < hi):
            n = nt.get(a, {})
            e = dict(addr='%#x' % a, size=min(sizes[a], hi - a), symbol='', kind='function', name=n.get('best_name', ''),
                     confidence=n.get('confidence', ''), packaged_verdict='not written')
            e.update(hf.get(a, {})); entries.append(e)
    goal = hints.get('goal') or [e['addr'] for e in entries if e['kind'] == 'function']
    return dict(run=row['id'], kind=row['kind'], range='%#x-%#x' % (lo, hi), goal=goal,
                start=hints.get('start', ''), notes=hints.get('notes', []),
                names='names are reconstructions: guesses with a confidence 0-100 unless marked verified', functions=entries)

# ------------------------------------------------------------------------------------------------ building
STATE_WORDS = {'packaged': 'open', 'claimed': 'claimed by %s', 'returned': 'returned by %s, being checked', 'confirmed': 'confirmed (%s)',
               'rejected': 'open again'}

def runs_table(text, rows, built):
    """README.md: the lines between `<!-- runs:begin -->` and `<!-- runs:end -->` are made here from tables/outside_runs.csv and each
    card's title line, so the table cannot fall behind the table of runs. Rows: the runs built now, and returned or confirmed ones."""
    b, e = '<!-- runs:begin -->', '<!-- runs:end -->'
    if b not in text or e not in text: sys.exit('outside/README.md has no %s ... %s block' % (b, e))
    out = ['| run | what | file | retail range | bytes | state |', '|---|---|---|---|---|---|']
    for r in rows:
        if r['id'] not in built and r['state'] not in ('returned', 'confirmed'): continue
        card = TPL + '/runs/%s/CARD.md' % r['id']
        title = open(card, encoding='utf-8').readline().lstrip('# ').strip() if os.path.exists(card) else r['kind']
        title = title.split(': ', 1)[-1]
        st = 'solved example' if r['kind'] == 'example' else STATE_WORDS.get(r['state'], r['state'])
        if '%s' in st: st = st % (r['contributor'] or '?')
        out.append('| %s | %s | `%s` | %s | %s | %s |' % (r['id'], title, os.path.basename(r['recon_file'].split(' (')[0]), r['retail_range'],
                                                         r['bytes'] or '-', st))
    return text[:text.index(b) + len(b)] + '\n' + '\n'.join(out) + '\n' + text[text.index(e):]

def main():
    a = sys.argv[1:]
    if '--selftest' in a: sys.exit(0 if selftest() else 1)
    out = os.path.abspath(a[a.index('--out') + 1]) if '--out' in a else os.path.join(os.path.dirname(ROOT), 'starsiege_outside')
    update = '--update' in a
    for bad in (ROOT, '/mnt/c/starsiege_exchange', '/mnt/c/starsiege_inbox'):
        if out == bad or out.startswith(bad + os.sep): sys.exit('refused: %s lies inside %s' % (out, bad))
    if update and not os.path.isdir(out + '/.git'): sys.exit('--update: %s is not a package with a git history' % out)
    if not update and os.path.exists(out): sys.exit('refused: %s exists (--update adds a commit to it; or move it away, or give --out)' % out)
    ident = identity()
    allrows = list(csv.DictReader(open(ROOT + '/tables/outside_runs.csv', newline='', encoding='utf-8')))
    want = a[a.index('--runs') + 1].split(',') if '--runs' in a else [r['id'] for r in allrows if r['state'] in ('packaged', 'claimed') or r['id'] == 'EXAMPLE']
    rows = [r for r in allrows if r['id'] in want]
    plan, refused = [], []                                             # (dest, bytes, source path or None)

    def add(src_abs, dest):
        relp = os.path.relpath(os.path.realpath(src_abs), ROOT)
        data = open(src_abs, 'rb').read()
        why = refuse(None if relp.startswith('..') else relp, data, ident)
        if why: refused.append((relp, why)); return
        if dest == 'README.md':                                        # the table of runs is made here: a generated file from now on
            data = runs_table(data.decode('utf-8'), allrows, want).encode('utf-8'); src_abs = None
            why = refuse('outside/README.md', data, ident)
            if why: refused.append(('README.md (made)', why)); return
        plan.append((dest, data, src_abs))

    for line in open(TPL + '/MANIFEST'):
        line = line.split('#')[0].strip()
        if not line: continue
        src, dest = line.split()
        if src.endswith('/'):
            for dp, dn, fn in os.walk(ROOT + '/' + src):
                dn[:] = sorted(d for d in dn if d != '__pycache__')
                for f in sorted(fn):
                    if f.endswith('.pyc'): continue
                    p = os.path.join(dp, f); add(p, os.path.join(dest, os.path.relpath(p, ROOT + '/' + src)))
        else: add(ROOT + '/' + src, dest)
    for r in rows:
        rid = r['id']; tdir = TPL + '/runs/' + rid
        hints = json.load(open(tdir + '/hints.json')) if os.path.exists(tdir + '/hints.json') else {}
        add(tdir + '/CARD.md', 'runs/%s/CARD.md' % rid)
        if r['kind'] in ('stuck-function', 'example'):
            add(ROOT + '/' + r['recon_file'], 'runs/%s/code/%s' % (rid, os.path.basename(r['recon_file'])))
        fj = json.dumps(functions_json(r, hints), indent=1).encode() + b'\n'
        why = refuse('outside/runs/%s/functions.json' % rid, fj, ident)
        if why: refused.append(('runs/%s/functions.json (made)' % rid, why))
        else: plan.append(('runs/%s/functions.json' % rid, fj, None))
    if refused:
        print('REFUSED (not copied):'); [print('  %s: %s' % (p, '; '.join(w))) for p, w in refused]
    env = dict(os.environ, GIT_AUTHOR_NAME=NEUTRAL[0], GIT_AUTHOR_EMAIL=NEUTRAL[1], GIT_COMMITTER_NAME=NEUTRAL[0], GIT_COMMITTER_EMAIL=NEUTRAL[1],
               TZ='UTC')                                               # UTC: a commit's time zone says where its author lives
    g = lambda *x: subprocess.run(['git', '-C', out, '-c', 'user.name=' + NEUTRAL[0], '-c', 'user.email=' + NEUTRAL[1],
                                   '-c', 'commit.gpgsign=false'] + list(x), capture_output=True, text=True, env=env, check=True).stdout
    kept, written = [], []
    if update:
        if g('status', '--porcelain').strip(): sys.exit('--update: %s has uncommitted or untracked files: commit or remove them first' % out)
        theirs, mine = set(), True                                     # files a commit by anyone but the neutral identity changed: never overwritten
        for line in g('log', '--format=@%an <%ae>', '--name-only').splitlines():
            if line.startswith('@'): mine = line[1:] == '%s <%s>' % NEUTRAL
            elif line.strip() and not mine: theirs.add(line.strip())
        tracked = set(g('ls-files').splitlines())
        for dest, data, src in plan:
            p = os.path.join(out, dest); d = dest.replace(os.sep, '/')
            if os.path.exists(p) and open(p, 'rb').read() == data: continue
            if d in theirs and os.path.exists(p): kept.append(d); continue
            os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'wb').write(data); written.append(dest)
        gone = sorted(tracked - {d.replace(os.sep, '/') for d, _, _ in plan})
        if gone: print('in the package, not built now (left in place; remove by hand if that is wanted): %s' % ', '.join(gone[:12]) + (' ...' if len(gone) > 12 else ''))
        if kept: print('KEPT, changed by a commit that is not ours (a merged return): %s\n  our text of these files was NOT written: merge by hand if ours must win' % ', '.join(kept))
    else:
        os.makedirs(out)
        for dest, data, src in plan:
            p = os.path.join(out, dest); os.makedirs(os.path.dirname(p), exist_ok=True)
            open(p, 'wb').write(data); written.append(dest)
            if src: shutil.copystat(src, p)
    bad = []                                                           # read back from disk: every file against its source
    for dest, data, src in plan:
        if dest.replace(os.sep, '/') in kept: continue
        got = open(os.path.join(out, dest), 'rb').read()
        want_h = sha(open(src, 'rb').read()) if src else sha(data)
        if sha(got) != want_h: bad.append(dest)
    scan = []                                                          # the finished folder as a whole, once more
    for dp, dn, fn in os.walk(out):
        dn[:] = [d for d in dn if d != '.git']
        for f in fn:
            p = os.path.join(dp, f)
            why = ['symbolic link'] if os.path.islink(p) else refuse('pkg/' + os.path.relpath(p, out), open(p, 'rb').read(), ident)
            if why: scan.append((os.path.relpath(p, out), why))
    if bad or scan:
        print('READ-BACK MISMATCH: %s' % bad if bad else '', 'SCAN FOUND: %s' % scan if scan else '')
        sys.exit('package NOT finished: %s (%s)' % (out, 'nothing was committed: `git -C %s checkout -- . && git -C %s clean -fd` undoes the update' % (out, out)
                                                    if update else 'remove it before trying again'))
    tot = sum(len(d) for _, d, _ in plan)
    print('package %s: %d files, %d B, all read back equal to their sources (sha256); %d refused%s' % (out, len(plan), tot, len(refused),
          '; update: %d written, %d kept' % (len(written), len(kept)) if update else ''))
    if '--no-git' in a: return
    if update:
        if not g('status', '--porcelain').strip(): print('git: nothing to update (the package is what the builder would make)'); return
        g('add', '-A'); g('commit', '-q', '-m', 'Package update: %s' % ', '.join(r['id'] for r in rows))
    else:
        g('init', '-q'); g('symbolic-ref', 'HEAD', 'refs/heads/main'); g('add', '-A')
        g('commit', '-q', '-m', 'Outside runs: %s' % ', '.join(r['id'] for r in rows))
    who = g('log', '-1', '--format=%an <%ae> / %cn <%ce> / %ad').strip()
    if not who.startswith('%s <%s> / %s <%s> / ' % (NEUTRAL * 2)) or not who.endswith('+0000'):
        sys.exit('commit identity is %r, not the neutral one in UTC: fix before pushing' % who)
    print('git: %s %s by %s (%d commit(s) in all; for the owner to push)' % ('update commit' if update else 'one commit', g('rev-parse', '--short', 'HEAD').strip(),
          who.split(' / ')[0], len(g('log', '--format=%h').split())))

if __name__ == '__main__':
    main()

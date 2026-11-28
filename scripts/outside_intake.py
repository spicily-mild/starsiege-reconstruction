"""outside_intake.py - take in a RETURNED outside run (docs/OUTSIDE_RUNS.md): compare what a contributor sent back with the package
we built, say what each changed file is, refuse what may not come in, and (with --apply) put the run's file into recon/ and report it
function by function. The returned tree is untrusted data: it is only read and compiled here; none of its tools or scripts is run.

usage (repo root): python3 -I scripts/outside_intake.py RUN --from DIR_OR_FILE [--base DIR] [--handle NAME] [--apply]
       python3 -I scripts/outside_intake.py --selftest [--base DIR]
  RUN        an id of tables/outside_runs.csv (OR-003)
  --from     the returned work: a checkout of the contributor's branch of the package repository, a folder that holds their
             runs/RUN/code/NAME.cpp, or the one .cpp itself; anywhere outside recon/ (suggested: data/outside_returns/RUN/HANDLE/)
  --base     the package as we built it (default ../starsiege_outside): what the return is compared with
  --handle   the contributor's handle for the record (the handle they chose; never a real name they did not publish themselves)
  --apply    copy the run's file to its recon_file path (bytes read back from disk and compared by sha256: this PC flips bits), keep the
             returned file and the run's notes under recon/notes/outside/RUN/, run scripts/port_file.py on it (work folder
             work/outside_intake) and set the row to state=returned. Without --apply nothing is written anywhere.
What it prints, per changed or added file of the return:
  RUN FILE   runs/RUN/code/NAME.cpp, the only file that is copied
  HEADER     include/...: never copied here; the diff goes to the headers owner as a change request (the port_file result below is then
             WITHOUT these changes: say so in the answer)
  NOTES      other files of runs/RUN/ (what was tried, the check output): kept with --apply
  NOT TAKEN  tools/, .claude/, docs/, other runs, anything else: changed tools are never run here
  REFUSED    forbidden content (scripts/outside_package.py refuse(), the rules the package is built with: exe/dll/obj, NUL bytes, a
             disassembly listing in any common form, a hex dump, the owner's identity) or a symbolic link (never followed: it could
             name any file of this machine). A refused file must also not be merged into the package repository: tell the owner to
             ask for its removal.
  FLAG       in the run file, new against the text we sent (for a back-port: against the Tribes file): `__emit__`, inline assembler,
             `#pragma option/inline/codeseg`, an #include with an absolute path, a drive letter or `..`. Bytes forced with `__emit__`
             or assembler are a copy of the exe, not a reconstruction: such a function is not accepted even when it reads EXACT.
Then, by hand (docs/OUTSIDE_RUNS.md "Confirming a return"): tools/check_state --full; ALL CHECKS PASSED -> state=confirmed and the
commit hash in tables/outside_runs.csv; else restore the file (`git -C recon checkout -- PATH`) and answer in the run's issue.
Gate (2026-11-28, round 1; --selftest): a copy of the built package stands in for eight returns, three of them with --apply into a
scratch recon/ (no port_file there): unchanged (0 files differ, row untouched) / the run file edited with CRLF (RUN FILE, copy
read back, LF as the file it replaces, state=returned) / a header edited (HEADER, not copied) / a tool edited (NOT TAKEN) / a
planted .exe (REFUSED) / an objdump-form listing in a note (REFUSED) / the run file and a folder replaced by symbolic links (both
REFUSED, nothing copied) / `__emit__` and an absolute #include added to the run file (two FLAGs): 8 of 8 as expected. Not in the
selftest: the real path, run once by hand and restored: the EXAMPLE with one CRLF comment line as a return, --apply: copied into
recon/ (read back, line ends made LF), port_file WHOLE 5 of 5, row set to returned; OR-003 unchanged: "no changed run file"."""
import csv, datetime, hashlib, io, os, re, shutil, subprocess, sys, tempfile
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
import outside_package as op                                           # refuse(), identity(): one set of rules for both directions
TABLE = ROOT + '/tables/outside_runs.csv'
SKIP_DIRS = {'.git', 'build', 'tribes', '__pycache__'}
FLAGS = [('__emit__ (bytes forced into the code)', re.compile(r'__emit__')),
         ('inline assembler', re.compile(r'\b(?:__asm|_asm|asm)\b\s*[\{\w]')),
         ('#pragma option/inline/codeseg', re.compile(r'^\s*#\s*pragma\s+(?:option|inline|codeseg)\b', re.M)),
         ('#include outside the include path', re.compile(r'^\s*#\s*include\s*[<"](?:[A-Za-z]:|[/\\]|[^">]*\.\.[/\\])', re.M))]

def sha(b): return hashlib.sha256(b).hexdigest()

def tree(top):
    """{package-relative path: absolute path} of a folder (or of one .cpp given alone: its base name under code/)"""
    out = {}
    for d, dn, fn in os.walk(top):
        dn[:] = [x for x in dn if x not in SKIP_DIRS]
        for f in fn + [x for x in dn if os.path.islink(os.path.join(d, x))]:      # a link to a folder is listed, never entered
            p = os.path.join(d, f); out[os.path.relpath(p, top).replace(os.sep, '/')] = p
        dn[:] = [x for x in dn if not os.path.islink(os.path.join(d, x))]
    return out

def classify(rel, run, name):
    if rel == 'runs/%s/code/%s' % (run, name): return 'RUN FILE'
    if rel.startswith('include/'): return 'HEADER'
    if rel.startswith('runs/%s/' % run): return 'NOTES'
    return 'NOT TAKEN'

def flags(new, old):
    """flag kinds that occur more often in the returned text than in the text it started from"""
    return [k for k, p in FLAGS if len(p.findall(new)) > len(p.findall(old))]

def examine(run, row, src, base, ident, tribes=ROOT + '/tribes'):
    """-> (rows [(kind, rel, note, absolute path)], run file absolute path or None, flags, counts)"""
    target = row['recon_file'].split(' (')[0].strip(); name = os.path.basename(target)
    if os.path.isfile(src): ret = {'runs/%s/code/%s' % (run, os.path.basename(src)): src}
    else: ret = tree(src)
    if not any(k.startswith('runs/') for k in ret) and any(k.lower() == name.lower() or k.lower().endswith('/' + name.lower()) for k in ret):
        ret = {('runs/%s/code/%s' % (run, os.path.basename(k)) if k.lower().endswith(name.lower()) else 'runs/%s/%s' % (run, k)): p
               for k, p in ret.items()}                                # a bare folder with the file and notes
    bt = tree(base) if os.path.isdir(base) else {}
    rows, runfile, fl = [], None, []
    for rel in sorted(ret):
        kind = classify(rel, run, name)
        if os.path.islink(ret[rel]):                                   # never followed: it could name any file of this machine
            rows.append(('REFUSED', rel, 'symbolic link to %r (was: %s)' % (os.readlink(ret[rel])[:60], kind), ret[rel])); continue
        data = open(ret[rel], 'rb').read()
        if rel in bt and sha(open(bt[rel], 'rb').read()) == sha(data): continue
        why = op.refuse('pkg/' + rel, data, ident)
        if why: rows.append(('REFUSED', rel, '; '.join(why) + ' (was: %s)' % kind, ret[rel])); continue
        note = 'added' if rel not in bt else 'changed'
        if kind == 'RUN FILE':
            runfile = ret[rel]
            old = open(bt[rel], 'rb').read() if rel in bt else b''
            if not old and row.get('tribes_file') and os.path.exists(os.path.join(tribes, row['tribes_file'])):
                old = open(os.path.join(tribes, row['tribes_file']), 'rb').read(); note += ' (flags against the Tribes file)'
            fl = flags(data.decode('latin-1'), old.decode('latin-1'))
            note += '; %d lines, %d with CRLF' % (data.count(b'\n'), data.count(b'\r\n'))
        elif kind == 'HEADER' and rel in bt:
            a = open(bt[rel], 'rb').read().decode('latin-1').splitlines(); b = data.decode('latin-1').splitlines()
            sa, sb = set(a), set(b)
            note += '; about +%d -%d lines' % (len([x for x in b if x not in sa]), len([x for x in a if x not in sb]))
        rows.append((kind, rel, note, ret[rel]))
    return rows, runfile, fl, (len(ret), len(bt))

def write_checked(dst, data):
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    with open(dst, 'wb') as f: f.write(data); f.flush(); os.fsync(f.fileno())
    back = open(dst, 'rb').read()
    if sha(back) != sha(data): sys.exit('READ-BACK MISMATCH writing %s: stop, the disk copy differs from what was written' % dst)

def set_row(table, run, **kw):
    raw = open(table, newline='', encoding='utf-8').read()
    rows = list(csv.DictReader(io.StringIO(raw)))
    cols = list(rows[0].keys())
    for r in rows:
        if r['id'] == run: r.update({k: v for k, v in kw.items() if v})
    out = io.StringIO(); w = csv.DictWriter(out, cols, lineterminator='\r\n' if '\r\n' in raw else '\n'); w.writeheader(); w.writerows(rows)
    write_checked(table, out.getvalue().encode('utf-8'))

def intake(run, src, base, handle, apply, recon_root=ROOT, table=TABLE, port=True):
    rows = list(csv.DictReader(open(table, newline='', encoding='utf-8')))
    row = next((r for r in rows if r['id'] == run), None)
    if row is None: sys.exit('%s is not in %s' % (run, os.path.relpath(table, ROOT)))
    if os.path.abspath(src).startswith(os.path.join(ROOT, 'recon') + os.sep): sys.exit('--from may not lie inside recon/')
    if not os.path.isdir(base): print('note: no package at %s (--base): every returned file counts as added' % base)
    res, runfile, fl, (nret, nbase) = examine(run, row, src, base, op.identity())
    print('%s (%s, state %s): returned tree %d files, package %d files, %d differ' % (run, row['kind'], row['state'], nret, nbase, len(res)))
    for kind, rel, note, _ in res: print('  %-9s %s  [%s]' % (kind, rel, note))
    for k in fl: print('  FLAG      the run file adds: %s' % k)
    if any(x[0] == 'HEADER' for x in res):
        print('  note: header changes are not copied; the function report is WITHOUT them (change request to the headers owner)')
    refused_run = any(x[0] == 'REFUSED' and 'was: RUN FILE' in x[2] for x in res)
    if refused_run: print('RESULT: the run file itself is refused: nothing to take in'); return 2
    if runfile is None: print('RESULT: no changed run file in the return'); return 1
    if not apply: print('RESULT: run file found; --apply copies it into recon/ and reports it'); return 0
    target = os.path.join(recon_root, row['recon_file'].split(' (')[0].strip())
    data = open(runfile, 'rb').read()
    keep = os.path.join(recon_root, 'recon', 'notes', 'outside', run)
    stamp = datetime.date.today().isoformat()
    write_checked(os.path.join(keep, '%s_%s_%s' % (stamp, re.sub(r'\W', '_', handle or 'unknown'), os.path.basename(target))), data)
    for kind, rel, note, path in res:
        if kind == 'NOTES': write_checked(os.path.join(keep, '%s_%s' % (stamp, rel.split('/', 2)[-1].replace('/', '_'))), open(path, 'rb').read())
    crlf_target = os.path.exists(target) and b'\r\n' in open(target, 'rb').read()
    out = data if (b'\r\n' in data) == crlf_target else (data.replace(b'\r\n', b'\n') if not crlf_target else data.replace(b'\r\n', b'\n').replace(b'\n', b'\r\n'))
    before = sha(open(target, 'rb').read())[:12] if os.path.exists(target) else 'new file'
    write_checked(target, out)
    print('copied to %s (was %s, now %s%s); returned file and notes kept in %s' % (os.path.relpath(target, recon_root), before, sha(out)[:12],
          '' if out == data else '; line ends changed to the file\'s own', os.path.relpath(keep, recon_root)))
    set_row(table, run, state='returned', contributor=handle or '', returned_date=stamp)
    if port:
        env = dict(os.environ, SS_WORK='work/outside_intake'); os.makedirs(ROOT + '/work/outside_intake', exist_ok=True)
        r = subprocess.run([ROOT + '/.venv/bin/python', ROOT + '/scripts/port_file.py', os.path.basename(target)[:-4]], capture_output=True, text=True, env=env, cwd=ROOT)
        print('\n'.join(l[:230] for l in (r.stdout + r.stderr).splitlines()[-14:]))
    print('RESULT: state=returned. Next: tools/check_state --full; PASSED -> state=confirmed + the commit hash; else `git -C recon checkout -- %s`'
          % os.path.relpath(target, os.path.join(recon_root, 'recon')))
    return 0

def selftest(base):
    if not os.path.isdir(base): sys.exit('selftest needs the built package at %s' % base)
    rows = list(csv.DictReader(open(TABLE, newline='', encoding='utf-8')))
    row = next(r for r in rows if r['kind'] == 'stuck-function'); run = row['id']
    relrun = 'runs/%s/code/%s' % (run, os.path.basename(row['recon_file'].split(' (')[0]))
    ok = 0; cases = []
    with tempfile.TemporaryDirectory() as tmp:
        def fresh(n):
            d = os.path.join(tmp, 'ret%d' % n); shutil.copytree(base, d, ignore=shutil.ignore_patterns('.git', 'build', 'tribes')); return d
        def fake_recon():
            r = os.path.join(tmp, 'root%d' % len(cases)); t = os.path.join(r, row['recon_file'].split(' (')[0])
            os.makedirs(os.path.dirname(t)); shutil.copy(os.path.join(base, relrun), t)
            os.makedirs(r + '/tables'); shutil.copy(TABLE, r + '/tables/outside_runs.csv'); return r, t
        def state(r): return next(x for x in csv.DictReader(open(r + '/tables/outside_runs.csv', newline='', encoding='utf-8')) if x['id'] == run)['state']
        def run_case(name, d, expect, apply=False):
            nonlocal ok
            r, t = fake_recon(); buf = io.StringIO(); old = sys.stdout; sys.stdout = buf
            try: intake(run, d, base, 'tester', apply, recon_root=r, table=r + '/tables/outside_runs.csv', port=False)
            finally: sys.stdout = old
            good = expect(buf.getvalue(), r, t); ok += good; cases.append(name); print('%-52s %s' % (name, 'as expected' if good else 'WRONG:\n' + buf.getvalue()))
        d = fresh(1); run_case('unchanged', d, lambda o, r, t: ' 0 differ' in o and state(r) == row['state'], apply=True)
        d = fresh(2); p = os.path.join(d, relrun); b = open(p, 'rb').read().replace(b'\r\n', b'\n')
        open(p, 'wb').write((b + b'// returned\n').replace(b'\n', b'\r\n'))
        run_case('run file edited, CRLF, --apply', d, lambda o, r, t: 'RUN FILE' in o and state(r) == 'returned' and
                 open(t, 'rb').read() == b + b'// returned\n' and os.path.isdir(r + '/recon/notes/outside/' + run), apply=True)
        d = fresh(3); h = sorted(x for x in os.listdir(d + '/include') if x.endswith('.h'))[0]; open(d + '/include/' + h, 'a').write('// changed\n')
        run_case('header edited', d, lambda o, r, t: 'HEADER    include/' + h in o and 'not copied' in o and 'RUN FILE' not in o)
        d = fresh(4); open(d + '/tools/check_run.py', 'a').write('# changed\n')
        run_case('tool edited', d, lambda o, r, t: 'NOT TAKEN tools/check_run.py' in o)
        d = fresh(5); open(d + '/runs/%s/Starsiege.exe' % run, 'wb').write(b'MZ\0\0')
        run_case('planted .exe', d, lambda o, r, t: 'REFUSED   runs/%s/Starsiege.exe' % run in o)
        d = fresh(6); open(d + '/runs/%s/notes.txt' % run, 'w').write('what I saw:\n  556b4c:\t8b d8                \tmov    ebx,eax\n')
        run_case('objdump listing in a note', d, lambda o, r, t: 'REFUSED   runs/%s/notes.txt' % run in o and 'listing' in o)
        d = fresh(8); os.remove(os.path.join(d, relrun)); os.symlink('/etc/hostname', os.path.join(d, relrun)); os.symlink('/etc', d + '/runs/%s/more' % run)
        run_case('the run file and a folder as symbolic links', d, lambda o, r, t: o.count('REFUSED') == 2 and 'symbolic link' in o and 'nothing to take in' in o, apply=True)
        d = fresh(7); open(os.path.join(d, relrun), 'a').write('#include "C:\\\\x\\\\y.h"\nvoid f() { __emit__(0x90); }\n')
        run_case('__emit__ and an absolute #include', d, lambda o, r, t: o.count('FLAG') == 2 and 'RUN FILE' in o)
    print('selftest: %d of %d as expected' % (ok, len(cases)))
    return ok == len(cases)

def main():
    a = sys.argv[1:]
    opt = lambda k, d=None: a[a.index(k) + 1] if k in a and a.index(k) + 1 < len(a) else d
    if '--selftest' in a: sys.exit(0 if selftest(opt('--base', os.path.join(os.path.dirname(ROOT), 'starsiege_outside'))) else 1)
    if not a or a[0].startswith('-') or not opt('--from'): sys.exit(__doc__)
    sys.exit(intake(a[0], opt('--from'), opt('--base', os.path.join(os.path.dirname(ROOT), 'starsiege_outside')), opt('--handle'), '--apply' in a))

if __name__ == '__main__':
    main()

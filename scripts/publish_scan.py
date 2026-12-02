#!/usr/bin/env python3
"""Scan THIS repository (every blob of its whole history, and its commit messages) before the owner pushes it to a private GitHub repository.

usage (repo root): python3 -I scripts/publish_scan.py [--lines CLASS] [--selftest]
  --lines CLASS   for one class of the table, print every path:line of the files in HEAD (never the matched text)
  --selftest      the classifier against planted blobs (the gate below)
Why (owner, 2026-12-02: "Also do 1b" = the main repository goes to GitHub too, private, pushed by him): a push sends the whole history, so
the scan reads every blob that any commit ever held, not only the files of today. Nothing is changed and nothing is sent anywhere.
One row per class: blobs in the history that hold it, how many of those are in HEAD (still in today's files), how many are history-only,
and a few example paths. The matched text is never printed.
Classes:
  forbidden path   a path under recon/ tribes/ data/ work/ ghidra/ in any commit (must be 0)
  binary           a NUL byte, or an extension of a program, library, archive or game file
  over 50 MB       GitHub warns at 50 MB and refuses 100 MB per file
  secret           a token or key form (GitHub, Anthropic, AWS, Slack, a private key block)
  password word    `password|passwd|secret|token|api key` followed by `=` or `:` and a value (many are game console variables: look)
  owner name / owner e-mail / account string / home path   read at run time from git config (user.name, user.email, outside.forbid) and
                   the home folder; counted, never printed
  phone / street / postal   the patterns of scripts/contact_scan.py (ONE definition, read from there): candidates, not findings
  e-mail           any address (community members' published addresses are history and are kept: for information)
  listing / hex dump   the rules of outside/tools/check_clean.py (ONE definition): disassembly listing lines, 16 or more byte pairs
  source quote     the exporter's rule (scripts/export_for_agents.py SRC): an #include, a class head, a method body, a recon/ or tribes/ path
  LAN address      192.168.x.x
Commit messages are scanned for the same classes (row group `messages`).
Limits: patterns only (a password written as prose is not found; a phone number without separators is not found); a blob is judged whole
(no diff view); packed files of the three other projects imported as tables are scanned like our own.
GATE (2026-12-02, 147th, one round): --selftest plants 12 blobs (a GitHub token, an Anthropic key form, a private key block, a password
assignment, the owner's name, e-mail and home path taken from the running config, a phone number, a street address, a NUL byte, a listing
line, a hex dump) and one clean text: 12 of 12 flagged with the right class, the clean text unflagged, and the tool's own source unflagged
(its first version held the planted strings as literals and flagged itself: that version was taken out of the unpushed history).
FIRST RUN (2026-12-02): 6,799 blobs, 1,089 commits. 0: forbidden path, secret, owner name, owner e-mail, account string, phone, listing,
over 50 MB. binary 541 (540 history only: a .venv committed once, 538 .pyc and libcapstone.so 9 MB; in HEAD tables/recordings_people.csv,
a NUL byte); password word 24 (all in that .venv); home path 1,699 (23 in HEAD); hex dump 32 (2 lab tables in HEAD); street 620 and
postal 874 are numbers and code (the 34 HEAD files sampled: no address); e-mail 62 (1 in HEAD, the neutral identity); one commit identity.
"""
import sys, os, re, subprocess, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FORBID_DIRS = ('recon/', 'tribes/', 'data/', 'work/', 'ghidra/')
BINEXT = ('.exe', '.dll', '.obj', '.lib', '.pdb', '.ilk', '.res', '.bin', '.zip', '.7z', '.rar', '.iso', '.vol', '.rec', '.dts', '.dml',
          '.bmp', '.pba', '.wav', '.ogg', '.gz', '.tar', '.pyc', '.i64', '.idb', '.veh', '.fvh', '.png', '.jpg', '.gif', '.pdf')
RX_KEYFORM = re.compile(rb'ghp_[A-Za-z0-9]{30,}|github_pat_[A-Za-z0-9_]{20,}|gh[ousr]_[A-Za-z0-9]{30,}|sk-ant-[A-Za-z0-9_-]{10,}|'
                    rb'AKIA[0-9A-Z]{16}|xox[baprs]-[A-Za-z0-9-]{10,}|-----BEGIN [A-Z ]*PRIVATE KEY-----')
RX_PWWORD = re.compile(rb'(?i)\b(?:password|passwd|secret|token|api[_-]?key)\b["\']?\s*[:=]\s*["\']?[^\s"\']{4,}')
LAN = re.compile(rb'\b192\.168\.\d{1,3}\.\d{1,3}\b')


def git(*a, inp=None):
    return subprocess.run(('git',) + a, cwd=ROOT, input=inp, capture_output=True).stdout


def load(path, names):
    """the named compiled patterns of another tool of ours, from its ONE definition: only the top-level assignments of those names are
    compiled (ast), the tool itself is not run (two of the three have no main guard)"""
    import ast
    src = open(path, encoding='utf-8').read()
    ns = {'re': re}
    for node in ast.parse(src).body:
        # the wanted names and the constants they are built from (`_OPND`): top-level NAME = ... with an upper-case or _ name
        if isinstance(node, ast.Assign) and all(isinstance(t, ast.Name) and (t.id in names or t.id.isupper() or t.id.startswith('_')) for t in node.targets):
            try: exec(compile(ast.Module([node], []), path, 'exec'), ns)
            except NameError: pass                      # a constant that needs the tool's own imports: not one of ours
    miss = [n for n in names if n not in ns]
    if miss: sys.exit('publish_scan: %s defines no %s' % (path, ', '.join(miss)))
    return [ns[n] for n in names]


def needles():
    out = collections.defaultdict(list)
    name = git('config', 'user.name').decode().strip()
    mail = git('config', 'user.email').decode().strip()
    if name:
        out['owner name'] += [name] + [p for p in name.split() if len(p) >= 5]
    if mail:
        out['owner e-mail'] += [mail]
        if len(mail.split('@')[0]) >= 5: out['owner e-mail'] += [mail.split('@')[0]]
    for v in git('config', '--local', '--get-all', 'outside.forbid').decode().split('\n'):
        if v.strip():
            out['account string'] += [v.strip()]
            if '@' in v and len(v.split('@')[0]) >= 5: out['account string'] += [v.strip().split('@')[0]]
    home = os.path.expanduser('~')
    if home and home != '/': out['home path'] += [home]
    # whole words only: a first name inside another word (`adjusting`) is no hit (first run 2026-12-02: 658 blobs, nearly all that word)
    return {k: [re.compile(re.escape(x.encode()) if k == 'home path' else rb'(?<![A-Za-z0-9])' + re.escape(x.encode()) + rb'(?![A-Za-z0-9])', re.I)
                for x in v] for k, v in out.items()}


def classify(path, data, need, pats):
    """-> {class: [line numbers]} for one blob (line 0 = the whole file)"""
    PHONE, STREET, POSTAL, MAIL, LISTING, HEXDUMP, SRC = pats
    hit = collections.defaultdict(list)
    if path.startswith(FORBID_DIRS): hit['forbidden path'].append(0)
    if b'\0' in data[:8192] or path.lower().endswith(BINEXT): hit['binary'].append(0)
    if len(data) > 50 * 1024 * 1024: hit['over 50 MB'].append(0)

    def lines_of(rx, cls, text=None):
        for m in rx.finditer(data if text is None else text):
            src = data if text is None else text
            hit[cls].append(src.count(b'\n' if text is None else '\n', 0, m.start()) + 1)
    lines_of(RX_KEYFORM, 'secret'); lines_of(RX_PWWORD, 'password word'); lines_of(LAN, 'LAN address')
    for cls, rxs in need.items():
        for rx in rxs: lines_of(rx, cls)
    if 'binary' not in hit:
        text = data.decode('latin-1')
        for rx, cls in ((PHONE, 'phone'), (STREET, 'street'), (POSTAL, 'postal'), (MAIL, 'e-mail'), (SRC, 'source quote')):
            lines_of(rx, cls, text)
        lines_of(LISTING, 'listing'); lines_of(HEXDUMP, 'hex dump')
    return {k: sorted(set(v)) for k, v in hit.items()}


def patterns():
    PHONE, STREET, POSTAL, MAIL = load(ROOT + '/scripts/contact_scan.py', ['PHONE', 'STREET', 'POSTAL', 'MAIL'])
    LISTING, HEXDUMP = load(ROOT + '/outside/tools/check_clean.py', ['LISTING', 'HEXDUMP'])
    SRC, = load(ROOT + '/scripts/export_for_agents.py', ['SRC'])
    return PHONE, STREET, POSTAL, MAIL, LISTING, HEXDUMP, SRC


ORDER = ['forbidden path', 'binary', 'over 50 MB', 'secret', 'password word', 'owner name', 'owner e-mail', 'account string', 'home path',
         'phone', 'street', 'postal', 'e-mail', 'listing', 'hex dump', 'source quote', 'LAN address']


def selftest():
    need, pats = needles(), patterns()
    name = git('config', 'user.name').decode().strip() or 'Nobody Special'
    mail = git('config', 'user.email').decode().strip() or 'nobody.special@example.org'
    home = os.path.expanduser('~')
    cases = [('secret', b'x = "ghp_' + b'A' * 36 + b'"\n'), ('secret', b'key sk-ant-' + b'b' * 24 + b'\n'),
             ('secret', b'-----BEGIN RSA ' + b'PRIVATE KEY-----\nabc\n'), ('password word', b'pass' + b'word = hunter2secret\n'),
             ('owner name', ('written by %s\n' % name).encode()), ('owner e-mail', ('mail %s now\n' % mail).encode()),
             ('home path', ('cd %s/x\n' % home).encode()), ('phone', b'call (555) 123' + b'-4567 today\n'),
             ('street', b'lives at 12 Example Str' + b'eet in town\n'), ('binary', b'MZ\0\0\x03'),
             ('listing', b'  401000:\t55                   \tpush   ebp\n'), ('hex dump', b' '.join(b'%02x' % x for x in range(0x40, 0x52)) + b'\n')]
    # the planted strings are built at run time: this file's own text must hold none of them (it is scanned like every other blob)
    ok = 0
    for cls, blob in cases:
        got = classify('docs/x.md', blob, need, pats)
        good = cls in got
        ok += good
        print('%-14s %s' % (cls, 'flagged' if good else 'MISSED (got %s)' % sorted(got)))
    clean = classify('docs/x.md', b'A plain line about the relink.\nNothing else here, 65.195% matching.\n', need, pats)
    print('clean text     %s' % ('unflagged' if not clean else 'FLAGGED %s' % sorted(clean)))
    own = classify('scripts/publish_scan.py', open(os.path.abspath(__file__), 'rb').read(), need, pats)
    bad = sorted(set(own) & {'secret', 'password word', 'phone', 'street', 'postal', 'listing', 'hex dump', 'owner name', 'owner e-mail'})
    print('own source     %s' % ('unflagged' if not bad else 'FLAGGED %s' % bad))
    print('selftest: %d of %d flagged, clean text %s, own source %s' % (ok, len(cases), 'unflagged' if not clean else 'flagged', 'unflagged' if not bad else 'flagged'))


def main():
    if '--selftest' in sys.argv: return selftest()
    want = sys.argv[sys.argv.index('--lines') + 1] if '--lines' in sys.argv else None
    need, pats = needles(), patterns()
    head = {}
    for ln in git('ls-tree', '-r', 'HEAD').decode('utf-8', 'replace').split('\n'):
        if '\t' in ln: head[ln.split()[2]] = ln.split('\t', 1)[1]
    objs = {}
    for ln in git('rev-list', '--all', '--objects').decode('utf-8', 'replace').split('\n'):
        p = ln.split(' ', 1)
        if len(p) == 2 and p[1]: objs.setdefault(p[0], p[1])
    info = git('cat-file', '--batch-check', inp=('\n'.join(objs) + '\n').encode()).decode().split('\n')
    blobs = [x.split()[0] for x in info if x.split()[1:2] == ['blob']]
    raw = git('cat-file', '--batch', inp=('\n'.join(blobs) + '\n').encode())
    pos, total = 0, 0
    rows = collections.defaultdict(lambda: [0, 0, []])       # class -> [blobs, in HEAD, example paths]
    lines_out = []
    for sha in blobs:
        e = raw.index(b'\n', pos); size = int(raw[pos:e].split()[2]); data = raw[e + 1:e + 1 + size]; pos = e + 2 + size
        total += size
        path = head.get(sha) or objs[sha]
        for cls, lns in classify(path, data, need, pats).items():
            r = rows[cls]; r[0] += 1
            if sha in head:
                r[1] += 1
                if cls == want: lines_out.append('%s: %s' % (path, ', '.join(str(x) for x in lns[:40])))
            if len(r[2]) < 4 and path not in r[2] and (sha in head or r[1] == 0): r[2].append(path + ('' if sha in head else ' (history only)'))
    if want:
        print('\n'.join(sorted(lines_out)) or 'no file in HEAD holds class %r' % want); return
    print('%d blobs in the history (%d B), %d of them in HEAD; %d commits' % (len(blobs), total, len(head), len(git('rev-list', '--all').split())))
    print('%-16s %7s %8s %9s  %s' % ('class', 'blobs', 'in HEAD', 'hist only', 'examples'))
    for cls in ORDER:
        n, h, ex = rows.get(cls, [0, 0, []])
        print('%-16s %7d %8d %9d  %s' % (cls, n, h, n - h, '; '.join(ex)[:150]))
    msgs = git('log', '--all', '--format=%H%x00%B%x01')
    mrows = collections.Counter()
    for m in msgs.split(b'\x01'):
        if b'\0' not in m: continue
        for cls in classify('MESSAGE', m.split(b'\0', 1)[1], need, pats): mrows[cls] += 1
    print('messages         ' + (', '.join('%s %d' % (c, mrows[c]) for c in ORDER if mrows.get(c)) or 'no class in any commit message'))
    au = collections.Counter(git('log', '--all', '--format=%an|%ae').decode().split('\n'))
    print('commit identities: %d distinct (author name and e-mail are part of every commit that is pushed)' % len([a for a in au if a]))


if __name__ == '__main__': main()

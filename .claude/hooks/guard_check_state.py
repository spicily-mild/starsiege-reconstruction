"""Decide whether a tool call writes to a path that every relink reads (the private include tree, the delinker).
Reads the PreToolUse JSON on stdin; prints a one-line reason when the call must be blocked, nothing otherwise.
Called by guard_check_state.sh only while tools/check_state runs.

Blocked (the protected path is the TARGET): a redirection (>, >>, tee) into it; sed -i / perl -i on it; cp, install, ln, dd with it
as destination; mv, rm, rmdir, unlink, truncate, touch, chmod, patch with it as an argument (rm and mv also on a parent folder);
git checkout/restore/reset/stash/clean/apply/mv/rm naming it; Python code (heredoc or -c) that opens it for writing, or removes,
renames or copies onto it, also through a variable that was assigned its name or a loop over such a variable, and (2026-11-30) by its
path relative to recon/ (`include/x.h`) when the code runs inside the recon repo; Edit/Write tools on it.
Also blocked (2026-11-26, the owner's word): `git stash`, `git checkout` and `git reset` anywhere in the recon repo (`git -C recon ...`,
after `cd recon`, or when the session's shell folder is inside recon/), with or without a path; `git stash list/show` pass.
Not blocked: reading it (grep, cat, cp FROM it, running the delinker), and text that merely names it (a heredoc into docs/, a
Python string written to another file). When a command cannot be parsed, the old broad rule applies (names the path + looks like a write)."""
import io, json, os, re, shlex, sys, tokenize

PROT = re.compile(r'recon/include(/|\b)|scripts/delink_retail\.py|(^|/)delink_retail\.py$')
PARENTS = {'recon', 'scripts', 'recon/include'}
OLD = re.compile(r"sed\s+-i|>\s*\S*(recon/include|delink_retail)|\b(cp|mv|tee|rm)\b|open\([^)]*[\x27\x22][wa]|\.write\(|git (checkout|restore)")
CONTROL = {';', '&&', '||', '|', '&', '|&', '(', ')', '\n', ';;'}
GIT_WRITE = {'checkout', 'restore', 'reset', 'stash', 'clean', 'apply', 'am', 'mv', 'rm', 'revert', 'merge', 'rebase', 'pull', 'cherry-pick'}
PY_WRITERS = {'write_text', 'write_bytes', 'unlink', 'rename', 'replace', 'remove', 'rmtree', 'move', 'copy', 'copy2', 'copyfile', 'copytree', 'truncate', 'touch'}


RECON_TREE = True                                # git stash/checkout/reset anywhere in the recon repo is blocked (guard_other_projects.py sets False)
TREE_GIT = {'stash', 'checkout', 'reset'}
RECON_REL = True                                 # `include/...` after `cd recon` / `git -C recon` is recon/include (guard_other_projects.py sets False: not its paths)
def prot(tok, in_recon=False):
    t = tok.strip('\'"')
    if PROT.search(t): return True
    return RECON_REL and in_recon and re.match(r'(\./)?include(/|$)', t) is not None


def in_recon_dir(p, cur):
    """Is the folder `p` (a `cd` or `git -C` argument) inside the recon repo? `cur` = the shell is inside it now (for a relative path)."""
    p = p.rstrip('/') or '/'
    if re.search(r'(^|/)recon(/|$)', p): return True
    if p.startswith(('/', '~', '$')): return False
    return bool(cur) and not p.startswith('..')


def split_heredocs(cmd):
    """-> (shell text without heredoc bodies, [(command word, body)])"""
    lines = cmd.split('\n'); out = []; docs = []; i = 0
    while i < len(lines):
        line = lines[i]; out.append(line); i += 1
        for m in re.finditer(r'<<-?\s*([\'"]?)([A-Za-z_][A-Za-z0-9_]*)\1', line):
            delim = m.group(2); body = []
            while i < len(lines) and lines[i].strip() != delim: body.append(lines[i]); i += 1
            i += 1
            head = line[:m.start()]
            seg = re.split(r'[;&|]+', head)[-1].split()
            word = next((w for w in seg if '=' not in w or w.startswith('-')), '') if seg else ''
            docs.append((word, '\n'.join(body)))
    return '\n'.join(out), docs


def python_writes(code, in_recon=False):
    """reason or None. Path-like literal naming a protected path that is opened for writing / removed / renamed, directly or via a name.
    in_recon (2026-11-30, the owner's word): the code runs with recon/ as its folder (the shell is inside the recon repo, the command
    has a `cd` into it, or the code itself calls chdir on it), so a literal `include/x.h` is recon/include. Before that day only the
    full `recon/include/...` counted in Python code: two heredocs wrote four headers while an agent's check ran (126th session)."""
    in_recon = in_recon or re.search(r'chdir\(\s*[\x27\x22][^\x27\x22]*\brecon/?[\x27\x22]', code) is not None
    rel = RECON_REL and in_recon and re.search(r'[\x27\x22](\./)?include/', code) is not None
    try: toks = [t for t in tokenize.generate_tokens(io.StringIO(code).readline) if t.type not in (tokenize.COMMENT, tokenize.NL, tokenize.INDENT, tokenize.DEDENT)]
    except Exception: return 'unparsed' if (PROT.search(code) or rel) and OLD.search(code) else None
    lines, cur = [], []
    for t in toks:
        if t.type == tokenize.NEWLINE or (t.type == tokenize.OP and t.string == ';'):
            if cur: lines.append(cur); cur = []
        else: cur.append(t)
    if cur: lines.append(cur)
    def pathlit(t):
        if t.type != tokenize.STRING: return False
        try: v = eval(t.string) if not t.string.lstrip('rRbBuU').startswith(('f', 'F')) else t.string
        except Exception: v = t.string
        if isinstance(v, bytes): v = v.decode('latin1')
        return isinstance(v, str) and len(v) < 300 and not re.search(r'\s', v) and prot(v, in_recon)
    OPENERS, CLOSERS = ('(', '[', '{'), (')', ']', '}')
    def mode_writes(t):
        v = t.string.lstrip('rRbBuUfF').strip('\'"')
        return re.fullmatch(r'[rwaxbtU+]{1,4}', v) is not None and re.search(r'[wax+]', v) is not None
    def call_args(s, j):
        """the call whose '(' is s[j], cut at its top-level commas -> [(first token, end)] per argument"""
        args = []; d = 0; a = i = j + 1
        while i < len(s):
            if s[i] in OPENERS: d += 1
            elif s[i] in CLOSERS:
                if d == 0: break
                d -= 1
            elif s[i] == ',' and d == 0: args.append((a, i)); a = i + 1
            i += 1
        args.append((a, i)); return args
    def mode_in(line, s, args, pos):
        """a string that is a write mode ('w', 'ab', 'r+', ...) in positional argument `pos` or in mode=..."""
        for n, (a, b) in enumerate(args):
            kw = b - a >= 2 and line[a].type == tokenize.NAME and s[a + 1] == '='
            if (s[a] == 'mode') if kw else (n == pos):
                if any(line[i].type == tokenize.STRING and mode_writes(line[i]) for i in range(a, b)): return True
        return False
    def open_writes(line, s, k):
        """Token k is a protected path (or a name bound to one). True when it lies in the FIRST argument of an enclosing
        open()/fdopen()/x.open() call whose mode writes, or when .open(<write mode>) is called on the expression holding it.
        A file name or an encoding is not a mode: open(X + 'wanted.csv', encoding='utf-8') is a read (false positive of 2026-11-22;
        before that day any string within seven tokens holding w, a, x or + counted, and a path inside os.path.join() was missed)."""
        d = 0
        for j in range(k - 1, -1, -1):                       # every bracket that encloses token k, innermost first
            if s[j] in CLOSERS: d += 1
            elif s[j] in OPENERS:
                if d: d -= 1; continue
                if s[j] == '(' and j >= 1 and s[j - 1] in ('open', 'fdopen'):
                    args = call_args(s, j)
                    if args[0][0] <= k < args[0][1] and mode_in(line, s, args, 1): return True
        d = 0; i = k + 1                                     # X.open('w'), Path(X).open('a'), Path(os.path.join(X, n)).open('w')
        if s[i:i + 3] == ['.', 'open', '(']: return mode_in(line, s, call_args(s, i + 2), 0)
        while i < len(s):
            if s[i] in OPENERS: d += 1
            elif s[i] in CLOSERS:
                if d: d -= 1
                elif s[i + 1:i + 4] == ['.', 'open', '('] and mode_in(line, s, call_args(s, i + 3), 0): return True
            i += 1
        return False
    def writes(line, names):
        s = [t.string for t in line]
        for k, t in enumerate(line):
            hit = pathlit(t) or (t.type == tokenize.NAME and t.string in names)
            if not hit: continue
            # open(X, 'w') / open(os.path.join(X, n), mode='a') / Path(X).open('w'): only the MODE argument counts (2026-11-22)
            if open_writes(line, s, k): return True
            # X.write_text(...), Path(X).unlink(), os.remove(X), shutil.copy(a, X), os.rename(X, b)
            if any(w in s for w in PY_WRITERS):
                for j, w in enumerate(s):
                    if w in PY_WRITERS and (abs(j - k) <= 12): return True
        return False
    names = set()
    for line in lines:
        s = [t.string for t in line]
        if any(pathlit(t) for t in line):
            if len(line) >= 2 and line[0].type == tokenize.NAME and s[1] == '=': names.add(s[0])
            if s[0] == 'for' and len(line) >= 2 and line[1].type == tokenize.NAME: names.add(s[1])
        if s[0] == 'for' and 'in' in s:                  # 2026-11-30: `for f in files:` where `files` holds a protected path binds f (and every loop name)
            k = s.index('in')
            if any(pathlit(t) or (t.type == tokenize.NAME and t.string in names) for t in line[k + 1:]):
                names.update(t.string for t in line[1:k] if t.type == tokenize.NAME)
        if writes(line, names): return 'Python code that writes to a protected path'
    return None


def flatten(text):
    """Unquoted newlines become ` ; `, unquoted comments are dropped, `\\<newline>` joins lines: one line for shlex."""
    out = []; q = None; i = 0; n = len(text); word_start = True
    while i < n:
        ch = text[i]
        if q == "'":
            out.append(ch); q = None if ch == "'" else q
        elif q == '"':
            if ch == '\\' and i + 1 < n: out.append(ch + text[i + 1]); i += 1
            else: out.append(ch); q = None if ch == '"' else q
        elif ch == '\\' and i + 1 < n:
            if text[i + 1] != '\n': out.append(ch + text[i + 1])
            i += 1
        elif ch in '\'"': q = ch; out.append(ch)
        elif ch == '\n': out.append(' ; ')
        elif ch == '#' and word_start:
            while i < n and text[i] != '\n': i += 1
            continue
        else: out.append(ch)
        word_start = ch in ' \t\n;&|(' and q is None
        i += 1
    return ''.join(out)


def shell_writes(cmd, depth=0, in0=False, tree0=False):
    text, docs = split_heredocs(cmd)
    for word, body in docs:
        w = word.rsplit('/', 1)[-1]
        if w.startswith('python'):
            # a heredoc is read before the words of the command: recon/ counts as its folder when the shell is anywhere inside the
            # recon repo or the command has a `cd` that names recon (broad on purpose: a refused call only waits for the check)
            r = python_writes(body, in0 or tree0 or re.search(r'\bcd\s+[^\s;&|]*\brecon\b', text) is not None)
            if r: return r
        elif w in ('sh', 'bash', 'dash') and depth < 3:
            r = shell_writes(body, depth + 1, in0, tree0)
            if r: return r
    if not PROT.search(text) and not re.search(r'\b(include|recon|scripts)\b', text) and not ((in0 or tree0) and re.search(r'\bgit\b', text)): return None
    try:
        lex = shlex.shlex(flatten(text), posix=True, punctuation_chars=True); lex.whitespace_split = True
        lex.commenters = ''
        toks = list(lex)
    except ValueError:
        return 'unparsed shell command that names a protected path and looks like a write' if PROT.search(text) and OLD.search(text) else None
    cmds, cur = [], []
    for t in toks:
        if t in CONTROL or (t and set(t) <= set(';&|')):
            if cur: cmds.append(cur); cur = []
        else: cur.append(t)
    if cur: cmds.append(cur)
    in_recon = in0; tree = tree0                     # tree: inside the recon repo (any depth); in_recon: in recon/ itself (include/ is relative to it)
    for c in cmds:
        # redirections
        args = []
        k = 0
        while k < len(c):
            t = c[k]
            if re.fullmatch(r'\d*(>>?|>\||&>>?|>&)', t) and k + 1 < len(c):
                if prot(c[k + 1], in_recon): return 'redirection into a protected path'
                k += 2; continue
            if re.fullmatch(r'\d*<+', t): k += 2; continue
            args.append(t); k += 1
        while args and (re.match(r'^[A-Za-z_][A-Za-z0-9_]*=', args[0]) or args[0] in ('sudo', 'command', 'time', 'nohup', 'exec', 'env')): args = args[1:]
        if not args: continue
        w = args[0].rsplit('/', 1)[-1]; rest = args[1:]
        nonopt = [a for a in rest if not a.startswith('-')]
        anyp = any(prot(a, in_recon) for a in rest)
        parent = any(a.rstrip('/').removeprefix('./') in PARENTS for a in nonopt)
        if w == 'cd' and nonopt: tree = in_recon_dir(nonopt[0], tree); in_recon = nonopt[0].rstrip('/').endswith('recon'); continue
        if w == 'tee' and anyp: return 'tee into a protected path'
        if w == 'sed' and anyp and any(re.match(r'^-[a-zA-Z]*i', a) or a.startswith('--in-place') for a in rest): return 'sed -i on a protected path'
        if w == 'perl' and anyp and any(re.match(r'^-[a-zA-Z0-9]*i', a) for a in rest): return 'perl -i on a protected path'
        if w in ('cp', 'install', 'ln', 'rsync', 'scp'):
            dest = None
            for j, a in enumerate(rest):
                if a in ('-t', '--target-directory') and j + 1 < len(rest): dest = rest[j + 1]
                elif a.startswith('--target-directory='): dest = a.split('=', 1)[1]
            if dest is None and nonopt: dest = nonopt[-1]
            if dest and prot(dest, in_recon): return '%s into a protected path' % w
        if w == 'dd' and any(a.startswith('of=') and prot(a[3:], in_recon) for a in rest): return 'dd into a protected path'
        if w in ('mv', 'rm', 'rmdir', 'unlink', 'truncate', 'touch', 'chmod', 'chown', 'patch', 'shred') and (anyp or (w in ('mv', 'rm') and parent)):
            return '%s on a protected path' % w
        if w == 'git':
            j = 0; gdir = in_recon; cdir = ''; tdir = tree
            while j < len(rest) and rest[j].startswith('-'):
                if rest[j] == '-C' and j + 1 < len(rest): cdir = rest[j + 1]; gdir = gdir or rest[j + 1].rstrip('/').endswith('recon'); tdir = in_recon_dir(rest[j + 1], tdir); j += 2
                elif rest[j] == '-c': j += 2
                else: j += 1
            if j < len(rest) and rest[j] in GIT_WRITE and any(prot(a, gdir) for a in rest[j + 1:]): return 'git %s on a protected path' % rest[j]
            # 2026-11-26 (owner: "block git stash, checkout and reset in recon/ while the lock file exists"): they change the files the
            # running check compiles whatever path they name (a `git -C recon stash` for a before/after comparison cost two more gate runs).
            # `stash list` / `stash show` only read. For the committed form of a file: git -C recon show HEAD:PATH > work/...
            if RECON_TREE and tdir and j < len(rest) and rest[j] in TREE_GIT and not (rest[j] == 'stash' and j + 1 < len(rest) and rest[j + 1] in ('list', 'show')):
                return 'git %s in recon/ changes the files the running check compiles' % rest[j]
            if j < len(rest) and rest[j] in GIT_WRITE | {'commit', 'add', 'push'} and cdir and prot(cdir): return 'git -C a protected path: %s' % rest[j]   # 2026-11-22: the -C folder itself
        if w.startswith('python') and '-c' in rest and rest.index('-c') + 1 < len(rest):
            r = python_writes(rest[rest.index('-c') + 1], in_recon or tree)
            if r: return r
        if w in ('sh', 'bash', 'dash') and '-c' in rest and rest.index('-c') + 1 < len(rest) and depth < 3:
            r = shell_writes(rest[rest.index('-c') + 1], depth + 1, in_recon, tree)
            if r: return r
    return None


def main():
    raw = sys.stdin.read()
    try: decide(raw)
    except Exception as e:                           # never fail open on a call that names a protected path
        if PROT.search(raw): print('guard error (%s) on a call that names a protected path' % type(e).__name__)


def decide(raw):
    d = json.loads(raw); t = d.get('tool_input', {}) or {}
    if d.get('tool_name') == 'Bash':
        cwd = os.path.abspath(d.get('cwd') or '.'); rec = os.path.join(os.getcwd(), 'recon')       # the hook runs from the project folder; cwd = the session's shell folder
        r = shell_writes(t.get('command', ''), 0, cwd == rec, cwd == rec or cwd.startswith(rec + os.sep))
        if r: print(r)
    else:
        p = t.get('file_path') or t.get('notebook_path') or ''
        if PROT.search(p): print(p)


main()

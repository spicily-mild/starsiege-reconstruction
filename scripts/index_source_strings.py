#!/usr/bin/env python3
"""Index string literals in a C/C++ source tree by enclosing function.

usage: python3 -I index_source_strings.py <src_root> <out.csv> [<funcs_out.csv>]

out.csv:        file,line,function,string,assert_macro  (one row per literal; adjacent literals joined;
                assert_macro names an enclosing Assert* call, whose text is compiled out of release builds)
funcs_out.csv:  file,line,function,end_line    (every function definition found)
Heuristic brace scanner, not a C++ parser: macros, templates and #if blocks
can confuse it. Function names are qualified as written (Class::method), and
inline methods in class bodies are qualified with the class name.
"""
import sys, os, re, csv

root, out = sys.argv[1], sys.argv[2]
funcs_out = sys.argv[3] if len(sys.argv) > 3 else None
CTRL = {'if', 'for', 'while', 'switch', 'catch', 'do', 'else', 'return', 'sizeof', 'defined'}
sig_re = re.compile(r'([A-Za-z_~][\w:~<>,\s\*&]*?)\s*\(([^()]|\([^()]*\))*\)\s*(const)?\s*(throw\s*\([^)]*\))?\s*(:[^{]*)?$', re.S)
name_re = re.compile(r'((?:[A-Za-z_]\w*(?:<[^<>]*>)?\s*::\s*)*~?[A-Za-z_]\w*|operator\s*[^\s(]+)\s*$')
cls_re = re.compile(r'\b(class|struct|union|namespace)\s+([A-Za-z_]\w*)[^;{]*$', re.S)

def unescape(s):
    out = []; i = 0
    while i < len(s):
        c = s[i]
        if c == '\\' and i + 1 < len(s):
            n = s[i + 1]; i += 2
            m = {'n': '\n', 't': '\t', 'r': '\r', '0': '\0', '\\': '\\', '"': '"', "'": "'", 'a': '\a'}
            if n in m: out.append(m[n])
            elif n == 'x':
                h = re.match(r'[0-9a-fA-F]{1,2}', s[i:]); out.append(chr(int(h.group(), 16))); i += len(h.group())
            else: out.append(n)
        else: out.append(c); i += 1
    return ''.join(out)

def scan(path, rel, rows, frows):
    src = open(path, encoding='latin-1').read()
    n = len(src); i = 0; line = 1
    header = []          # text since last ; { }
    stack = []           # (kind, name, start_line)
    pending = []         # adjacent string literal pieces
    pending_line = 0
    paren = 0; asserts = []   # paren depths at which an Assert* macro call opened
    def flush():
        nonlocal pending
        if pending:
            fn = next((s[1] for s in reversed(stack) if s[0] == 'func'), '<global>')
            rows.append((rel, pending_line, fn, unescape(''.join(pending)), asserts[-1][1] if asserts else ''))
            pending = []
    while i < n:
        c = src[i]
        if c == '\n':
            line += 1; header.append(' '); i += 1
            # preprocessor line?
            j = i
            while j < n and src[j] in ' \t': j += 1
            if j < n and src[j] == '#':
                while j < n and src[j] != '\n':
                    if src[j] == '\\' and j + 1 < n and src[j + 1] == '\n': line += 1; j += 1
                    j += 1
                # keep strings in #define bodies out of function attribution
                i = j
            continue
        if src.startswith('//', i):
            while i < n and src[i] != '\n': i += 1
            continue
        if src.startswith('/*', i):
            j = src.find('*/', i + 2); j = n if j < 0 else j + 2
            line += src.count('\n', i, j); i = j; header.append(' '); continue
        if c == '"':
            j = i + 1; buf = []
            while j < n and src[j] != '"':
                if src[j] == '\\': buf.append(src[j:j + 2]); j += 2
                else:
                    if src[j] == '\n': break
                    buf.append(src[j]); j += 1
            if not pending: pending_line = line
            pending.append(''.join(buf)); header.append('""'); i = j + 1
            continue
        if c == "'":
            j = i + 1
            while j < n and src[j] != "'" and src[j] != '\n':
                j += 2 if src[j] == '\\' else 1
            header.append("' '"); i = j + 1; continue
        if not c.isspace() and pending: flush()
        if c == '(':
            paren += 1
            m = re.search(r'\b(Assert\w*)\s*$', ''.join(header[-40:]))
            if m: asserts.append((paren, m.group(1)))
        elif c == ')':
            if asserts and asserts[-1][0] == paren: asserts.pop()
            paren = max(0, paren - 1)
        if c in ';{}':
            if c != ';': paren = 0; asserts.clear()
            h = ''.join(header).strip()
            if c == '{':
                kind, name = 'block', ''
                m = cls_re.search(h)
                hs = re.sub(r'\s+', ' ', h)
                sm = sig_re.search(hs) if '(' in hs else None
                if sm and not m:
                    nm = name_re.search(hs[:hs.find('(', len(hs) - len(sm.group(0)))])
                    if nm and nm.group(1).split('::')[-1].strip() not in CTRL and not any(s[0] == 'func' for s in stack):
                        kind = 'func'; name = re.sub(r'\s+', '', nm.group(1))
                        if '::' not in name:
                            cl = [s[1] for s in stack if s[0] in ('class', 'struct')]
                            if cl: name = cl[-1] + '::' + name
                elif m and m.group(1) != 'namespace' and not any(s[0] == 'func' for s in stack):
                    kind, name = ('class' if m.group(1) != 'union' else 'block'), m.group(2)
                stack.append((kind, name, line))
            elif c == '}':
                if stack:
                    k, nm, ln = stack.pop()
                    if k == 'func' and frows is not None: frows.append((rel, ln, nm, line))
            header = []
        else:
            header.append(c)
        i += 1
    flush()

rows, frows = [], []
for dp, dn, fn in os.walk(root):
    dn[:] = [x for x in dn if not x.startswith('.')]
    for f in fn:
        if f.lower().endswith(('.cpp', '.c', '.h', '.hpp', '.cc')):
            p = os.path.join(dp, f)
            scan(p, os.path.relpath(p, root), rows, frows)
with open(out, 'w', newline='') as fh:
    w = csv.writer(fh); w.writerow(['file', 'line', 'function', 'string', 'assert_macro']); w.writerows(rows)
if funcs_out:
    with open(funcs_out, 'w', newline='') as fh:
        w = csv.writer(fh); w.writerow(['file', 'line', 'function', 'end_line']); w.writerows(frows)
print('literals', len(rows), 'functions', len(frows))

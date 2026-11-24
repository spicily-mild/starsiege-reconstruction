#!/usr/bin/env python3
"""Probe tool (2026-11-23): make a Borland C++ 5.02 readable copy of a THIRD PARTY's reconstructed Tribes game headers.

The TribesRebirth repository (github.com/AltimorTASDK/TribesRebirth, our tribes/ at its only head 1105fd0) never held the game headers
(program/inc = Player.h). Its fork AlexHuck/TribesRebirth (head cf52c2e, 2021-08-29) adds 213 files there. THEY ARE NOT DYNAMIX
FILES: the fork's commit 156bd74 says "Attempted to reconstruct the missing ~/program/inc/ header files. There will very likely be
many issues here, lots of guessed constant values and uncertainty in how the inheritance hierarchy is laid out" (written for Visual
Studio 2019 against Tribes 1.11). So: member NAMES are fixed by the Tribes .cpp files that use them, member ORDER, class sizes and
constants are that author's guesses. Two uses: (1) this copy lets tribes/program/code compile for scripts/probes/tribes_program_sweep.py
(which Tribes game functions exist in retail 1.000 under other names); (2) the NAMES in the headers are read before a class run
(scripts/fork_names.py; owner, 2026-11-23: "the class names etc are likely HIGHLY informed you need that information"). Not evidence
for a layout: a file that is back-ported gets its own header in recon/include, decided from retail.

usage (repo root):  python3 -I scripts/probes/fork_headers_bc5.py SRC_INC OUT_INC [--patches FILE]
  SRC_INC  the exported fork folder (git -C tribes archive cf52c2e program/inc | tar -x -C data/tribes_forks/alexhuck_cf52c2e)
  OUT_INC  the changed copy (data/tribes_forks/alexhuck_cf52c2e_bc5/program/inc); SRC_INC is never written
Changes (text only, the same for every file): `#pragma once` -> an include guard (5.02 has no such pragma); `) override` and
`) const override` -> without the word; `nullptr` -> `0`; `throw std::exception(..);` -> `;`; `uint32_t` -> `unsigned int`.
Gate (the known truth is the compiler): files of tribes/program/code that compile with the copy on the include path; the score is
printed by tribes_program_sweep.py --fork. Result 2026-11-23, 18 rounds (stop rule: two rounds under 3 files): start 35 of 205, final
116 of 205 (56.6%); the rest: 89 fork headers are EMPTY (only the guard), recon/include/PlayerManager.h (Starsiege 1999) shadows the fork's,
and the remaining members/classes are the fork author's guesswork (docs: recon/notes/fork_headers_bc5_patches.txt for per-file patches).
Second argument --patches FILE: per-file text patches kept in the private recon repository (they quote header text).
"""
import os, re, sys

def convert(name, text):
    n = dict(perstag=0, enumbase=0, dsemi=0, sconst=0, parent=0, sealed=0, cinc=0, alias=0, random=0, pragma=0, override=0, nullptr=0, throw=0, uint=0)
    guard = '_FORK_' + re.sub(r'[^A-Za-z0-9]', '_', name).upper() + '_'
    def once(m):
        n['pragma'] += 1
        return '#ifndef %s\n#define %s' % (guard, guard)
    text, k = re.subn(r'^[ \t]*#[ \t]*pragma[ \t]+once[ \t]*\r?$', once, text, count=1, flags=re.M)
    if k: text = text.rstrip('\r\n') + '\n#endif // %s\n' % guard
    text, n['override'] = re.subn(r'(\)\s*(?:const\s*)?)override\b', r'\1', text)
    text, n['nullptr'] = re.subn(r'\bnullptr\b', '0', text)
    text, n['throw'] = re.subn(r'\bthrow\s+std::exception\s*\([^;]*\)\s*;', ';', text)
    text, k = re.subn(r'\b(class|struct)(\s+\w+)\s+sealed\b', r'\1\2', text); n['sealed'] = k
    text, k = re.subn(r'#\s*include\s*<c(time|stdlib|string|stdio|math|assert|stddef|limits)>', r'#include <\1.h>', text); n['cinc'] = k
    text, k = re.subn(r'^(\s*)using\s+(\w+)\s*=\s*([^;]+?)\s*;', r'\1typedef \3 \2;', text, flags=re.M); n['alias'] = k
    text, k = re.subn(r'^(\s*)extern\s+Random\s+random\s*;', r'\1#include <stdlib.h>\n\1#define random fork_random\n\1extern Random random;', text, flags=re.M); n['random'] = k
    text, k = re.subn(r'(\b(?:class|struct)\s+\w+\s*:\s*public\s+((?:\w+::)+)(\w+)[^{;]*\{(?:\s|//[^\n]*\n)*)typedef\s+\3\s+Parent\s*;', r'\1typedef \2\3 Parent;', text); n['parent'] = k
    text, k = re.subn(r'^([ \t]+)static\s+const\s+(?:int|size_t|unsigned(?:\s+int)?|long|short|char|BYTE|DWORD|WORD|(?:U?Int(?:8|16|32))|(?:unsigned\s+char))\s+(\w+)\s*=\s*([^;]+);',
                      r'\1enum { \2 = \3 };', text, flags=re.M); n['sconst'] = k
    text, k = re.subn(r'\benum(\s+\w+)\s*:\s*(?:unsigned\s+)?(?:DWORD|BYTE|WORD|int|char|short|long|U?Int(?:8|16|32)|uint\w*)\b', r'enum\1', text); n['enumbase'] = k
    text, k = re.subn(r'(\w);;[ \t]*$', r'\1;', text, flags=re.M); n['dsemi'] = k
    text, k = re.subn(r'^//[ \t]*(#define\s+\w+PersTag\b)', r'\1', text, flags=re.M); n['perstag'] = k
    text, n['uint'] = re.subn(r'\buint32_t\b', 'unsigned int', text)
    for a, b in (('uint8_t', 'unsigned char'), ('uint16_t', 'unsigned short'), ('int32_t', 'int'), ('int16_t', 'short'), ('int8_t', 'signed char')):
        text, k = re.subn(r'\b%s\b' % a, b, text); n['uint'] += k
    return text, n

def load_patches(path):
    """Patch file (private, recon/notes): sections '@@ FileName.h' (name match is case-insensitive); inside a section a line
    'prepend: TEXT' / 'append: TEXT' adds a line at the top / bottom, 's/REGEX/REPLACEMENT/' (python re, MULTILINE, '/' escaped as \\/)
    changes the text. '#' at line start = comment. Rules apply in file order after the generic rules."""
    pat, cur = {}, None
    for ln in open(path, encoding='latin-1').read().split('\n'):
        ln = ln.rstrip('\r')
        if not ln.strip() or ln.startswith('#'): continue
        if ln.startswith('@@'):
            cur = pat.setdefault(ln[2:].strip().lower(), []); continue
        if cur is None: sys.exit('patch line before any @@: ' + ln)
        if ln.startswith('prepend:'): cur.append(('prepend', ln[8:].strip()))
        elif ln.startswith('append:'): cur.append(('append', ln[7:].strip()))
        elif ln.startswith('s/'):
            parts = re.split(r'(?<!\\)/', ln[2:])
            if len(parts) < 2: sys.exit('bad s/// line: ' + ln)
            cur.append(('sub', re.compile(parts[0].replace('\\/', '/'), re.M), parts[1].replace('\\/', '/')))
        else: sys.exit('bad patch line: ' + ln)
    return pat

def apply_patches(rules, text):
    pre, post = [], []
    for r in rules:
        if r[0] == 'prepend': pre.append(r[1])
        elif r[0] == 'append': post.append(r[1])
        else: text = r[1].sub(r[2], text)
    return '\n'.join(pre + ['']) * bool(pre) + text + ('\n' + '\n'.join(post) + '\n' if post else '')

def main():
    args = sys.argv[1:]
    patches = {}
    if '--patches' in args:
        i = args.index('--patches'); patches = load_patches(args[i + 1]); del args[i:i + 2]
    if len(args) != 2: sys.exit(__doc__)
    src, out = args
    if os.path.abspath(out).startswith(os.path.abspath(src) + os.sep) or os.path.abspath(out) == os.path.abspath(src):
        sys.exit('OUT_INC must not be SRC_INC or inside it')
    os.makedirs(out, exist_ok=True)
    tot = dict(perstag=0, enumbase=0, dsemi=0, sconst=0, parent=0, sealed=0, cinc=0, alias=0, random=0, files=0, pragma=0, override=0, nullptr=0, throw=0, uint=0)
    for fn in sorted(os.listdir(src)):
        p = os.path.join(src, fn)
        if not os.path.isfile(p): continue
        text = open(p, 'rb').read().decode('latin-1')
        new, n = convert(fn, text)
        if fn.lower() in patches: new = apply_patches(patches[fn.lower()], new)
        open(os.path.join(out, fn), 'wb').write(new.encode('latin-1'))
        tot['files'] += 1
        for k in n: tot[k] += n[k]
    print('fork_headers_bc5: %(files)d files; include guards %(pragma)d, override removed %(override)d, nullptr %(nullptr)d, '
          'throw std::exception %(throw)d, uint32_t %(uint)d, commented PersTag defines restored %(perstag)d, enum base removed %(enumbase)d, double-semicolon %(dsemi)d, static const int -> enum %(sconst)d, qualified Parent typedef %(parent)d, sealed %(sealed)d, c-headers %(cinc)d, alias %(alias)d, random %(random)d' % tot)

if __name__ == '__main__':
    main()

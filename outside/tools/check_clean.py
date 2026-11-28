"""check_clean.py - run before every commit or pull request: is anything about to leave your machine that may not (game files, compiler
files, disassembly)? The same rules the project applies when it builds this package.

usage (from the package folder):
  python tools/check_clean.py              every file git would commit (tracked, and new files that .gitignore does not hide)
  python tools/check_clean.py PATH ...     these files or folders
  python tools/check_clean.py --selftest   the rules against planted files
REFUSED (printed with the reason; exit code 1): a file under tribes/ or build/; file types .exe .dll .obj .lib .pdb .ilk .il? .res
.bin .tds .map; a file with a NUL byte (binary); a line that looks like a disassembly listing (an address, then an
instruction with its operand: objdump, Ghidra and IDA forms, also behind a comment mark); a hex dump (16 or more byte pairs in a
row); a symbolic link (it would publish a path of your machine). Exit code 0: clean.
A short instruction quoted in a comment as evidence (`// retail keeps this in ebx`) is fine and passes.
Gate (2026-11-28, round 2 after the lead's recheck widened the listing rule): --selftest plants 16 cases (tribes/, build/, .exe, .obj,
.tds, .map, NUL byte, hex dump, a symbolic link, and a listing in seven forms: bare, objdump, Ghidra, IDA, behind `//`, `0x`, a lone
`ret`) and five clean texts (an evidence comment, an offset comment with prose after an address, `// 0xA and 0xB`, a card's sentence and
table row, a check_run table line): 16 of 16 refused, 5 of 5 passed. False hits of the listing rule on the
project's own 1,272 source files: 0."""
import os, re, subprocess, sys, tempfile
PKG = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BAD_EXT = ('.exe', '.dll', '.obj', '.lib', '.pdb', '.ilk', '.res', '.bin', '.tds', '.map')
# A listing line = an address, optionally byte columns, then an instruction WITH an operand. Forms covered (2026-11-28, the lead's
# recheck: the first rule knew only the bare `4be580  mov eax, ebx`): objdump (`  4be580:\t8b d8\tmov ebx,eax`), Ghidra and IDA
# (`.text:004BE580 mov ebx, eax`, upper case, byte columns), a `0x` prefix, and any of them behind a comment mark (// * # ;).
# The operand is required so that prose passes (`// 0x4be62c call of loadByTag differs`); `and`/`or` are left out as mnemonics
# (`// 0x464974 and 0x464b60` is prose: 5 such lines in the project's 1,272 sources, the only false hits there).
_OPND = rb'(?:e?[abcd]x|e?[sd]i|e?[sb]p|[abcd][lh]|\[|[dq]?word\b|byte\b|0x[0-9a-f]+|[0-9a-f]{2,}h?\b|short\b|near\b|st\b|sub_|loc_|\w+::|@\w|<)'
LISTING = re.compile(rb'(?mi)^\s*(?://+|/?\*+|#|;)?\s*(?:\.?\w{1,8}:)?(?:0x)?[0-9a-f]{5,8}:?\s+(?:(?:[0-9a-f]{2} ){1,12}\s*)?'
                     rb'(?:(?:mov[sz]?x?|push|pop|call|lea|jmp|add|sub|cmp|test|xor|inc|dec|fld|fstp|j[a-z]{1,3})\s+' + _OPND +
                     rb'|ret[nf]?\s*(?:0x[0-9a-f]+|\d+)?\s*$)')
HEXDUMP = re.compile(rb'(?i)\b(?:[0-9a-f]{2}[ ,]){16,}')

def reasons(rel, data, link=False):
    why = ['symbolic link'] if link else []
    top = rel.replace('\\', '/').split('/')[0]
    if top in ('tribes', 'build'): why.append('under %s/' % top)
    low = rel.lower()
    if low.endswith(BAD_EXT) or re.search(r'\.il.$', low): why.append('file type %s' % os.path.splitext(rel)[1])
    if b'\0' in data: why.append('binary (NUL byte)')
    m = LISTING.search(data)
    if m: why.append('disassembly-listing line: %r' % m.group(0).strip()[:40])
    if HEXDUMP.search(data): why.append('hex dump')
    return why

def files(args):
    if args:
        out = []
        for a in args:
            if os.path.isdir(a):
                for dp, dn, fn in os.walk(a):
                    dn[:] = [d for d in dn if d != '.git']
                    out += [os.path.join(dp, f) for f in fn]
            else: out.append(a)
        return out
    try:
        r = subprocess.run(['git', '-C', PKG, 'ls-files', '--cached', '--others', '--exclude-standard', '-z'], capture_output=True)
        if r.returncode == 0: return [os.path.join(PKG, p) for p in r.stdout.decode('utf-8', 'replace').split('\0') if p]
    except OSError: pass
    out = []
    for dp, dn, fn in os.walk(PKG):
        dn[:] = [d for d in dn if d not in ('.git', 'tribes', 'build')]
        out += [os.path.join(dp, f) for f in fn]
    return out

def selftest():
    bad = [('tribes/darkstar/x.h', b'int a;\n'), ('build/obj/x.log', b'ok\n'), ('runs/OR-003/x.exe', b'MZ'), ('a.obj', b'\x80'),
           ('a.tds', b'x'), ('runs/OR-003/n.txt', b'a\0b'), ('runs/OR-003/notes.txt', b'tried:\n  556b58  mov esi, ecx\n'),
           ('runs/OR-003/d.txt', b' '.join(b'%02x' % i for i in range(20)) + b'\n'), ('x.map', b'x'),
           ('runs/OR-003/objdump.txt', b'  556b4c:\t8b d8                \tmov    ebx,eax\n'),
           ('runs/OR-003/ghidra.txt', b'        004be558 53              PUSH       EBX\n'),
           ('runs/OR-003/ida.txt', b'.text:004BE55D                 call    sub_5C0924\n'),
           ('runs/OR-003/code/c.cpp', b'// 556b4c  mov ebx, eax\n// 556b4e  push esi\nint a;\n'),
           ('runs/OR-003/0x.txt', b'0x00556b4c  mov ebx, eax\n'), ('runs/OR-003/ret.txt', b'4be57c  ret\n')]
    good = [('runs/OR-003/code/SaveGame.cpp', b'// retail keeps this in ebx (mov ebx, eax at +0xc)\nint a;\n'),
            ('runs/OR-003/code/a.cpp', b'   Int32 a;   // +0x2e0 (GUESS 0.3)\n// 0x4be558 ctor, 0x4be580 dtor\n// 0x4be62c call of loadByTag differs\n'),
            ('runs/OR-003/code/b.cpp', b'// 0x464974 and 0x464b60 are the two callers\n'),
            ('runs/OR-003/notes.md', b'The first difference is at +0xc (`mov ebx, ecx` here, `mov esi, ecx` in retail).\n| 0x556b4c | 327 | name |\n'),
            ('runs/OR-003/out.txt', b'@SaveGame@loadSlotFile$qqrp10SimManageripxc  556b4c    name     327   327  DIFF  96.9  +0xd  compiled: mov ebx, ecx   |   retail: mov esi, ecx\n')]
    n = sum(bool(reasons(p, d)) for p, d in bad) + bool(reasons('tribes_link', b'', True))
    for p, d in bad: print('%-30s %s' % (p, reasons(p, d) or 'PASSED (wrong)'))
    ok = sum(not reasons(p, d) for p, d in good)
    for p, d in good: print('%-30s %s' % (p, 'passed' if not reasons(p, d) else 'REFUSED (wrong): %s' % reasons(p, d)))
    print('selftest: %d of %d refused; %d of %d clean files passed' % (n, len(bad) + 1, ok, len(good)))
    return n == len(bad) + 1 and ok == len(good)

def main():
    if '--selftest' in sys.argv: return 0 if selftest() else 1
    bad = []
    for p in files([a for a in sys.argv[1:] if not a.startswith('-')]):
        rel = os.path.relpath(os.path.abspath(p), PKG)
        if os.path.islink(p): bad.append((rel, reasons(rel, b'', True))); continue
        try: data = open(p, 'rb').read()
        except OSError: continue
        why = reasons(rel, data)
        if why: bad.append((rel, why))
    for p, w in bad: print('REFUSED %s: %s' % (p, '; '.join(w)))
    print('check_clean: %s' % ('%d file(s) must not be committed or sent' % len(bad) if bad else 'clean'))
    return 1 if bad else 0

if __name__ == '__main__':
    sys.exit(main())

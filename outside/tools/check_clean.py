"""check_clean.py - run before every commit or pull request: is anything about to leave your machine that may not (game files, compiler
files, disassembly)? The same rules the project applies when it builds this package.

usage (from the package folder):
  python tools/check_clean.py              every file git would commit (tracked, and new files that .gitignore does not hide)
  python tools/check_clean.py PATH ...     these files or folders
  python tools/check_clean.py --selftest   the rules against planted files
REFUSED (printed with the reason; exit code 1): a file under tribes/ or build/; file types .exe .dll .obj .lib .pdb .ilk .il? .res
.bin .tds .map; a file with a NUL byte (binary); a line that looks like a disassembly listing (an address followed by an
instruction: `^\\s*[0-9a-f]{6,8}\\s+(mov|push|call|lea|jmp)\\b`); a hex dump (16 or more byte pairs in a row). Exit code 0: clean.
A short instruction quoted in a comment as evidence (`// retail keeps this in ebx`) is fine and passes.
Gate (2026-11-28, round 1): --selftest plants 9 files (tribes/, build/, .exe, .obj, .tds, NUL byte, listing line, hex dump, .map) and
a clean .cpp with an evidence comment: 9 of 9 refused, the clean one passed."""
import os, re, subprocess, sys, tempfile
PKG = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BAD_EXT = ('.exe', '.dll', '.obj', '.lib', '.pdb', '.ilk', '.res', '.bin', '.tds', '.map')
LISTING = re.compile(rb'(?m)^\s*[0-9a-f]{6,8}\s+(mov|push|call|lea|jmp)\b')
HEXDUMP = re.compile(rb'(?i)\b(?:[0-9a-f]{2}[ ,]){16,}')

def reasons(rel, data):
    why = []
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
           ('runs/OR-003/d.txt', b' '.join(b'%02x' % i for i in range(20)) + b'\n'), ('x.map', b'x')]
    good = ('runs/OR-003/code/SaveGame.cpp', b'// retail keeps this in ebx (mov ebx, eax at +0xc)\nint a;\n')
    n = sum(bool(reasons(p, d)) for p, d in bad)
    for p, d in bad: print('%-30s %s' % (p, reasons(p, d) or 'PASSED (wrong)'))
    ok = not reasons(*good)
    print('selftest: %d of %d refused; clean file %s' % (n, len(bad), 'passed' if ok else 'REFUSED (wrong)'))
    return n == len(bad) and ok

def main():
    if '--selftest' in sys.argv: return 0 if selftest() else 1
    bad = []
    for p in files(sys.argv[1:]):
        try: data = open(p, 'rb').read()
        except OSError: continue
        why = reasons(os.path.relpath(os.path.abspath(p), PKG), data)
        if why: bad.append((os.path.relpath(os.path.abspath(p), PKG), why))
    for p, w in bad: print('REFUSED %s: %s' % (p, '; '.join(w)))
    print('check_clean: %s' % ('%d file(s) must not be committed or sent' % len(bad) if bad else 'clean'))
    return 1 if bad else 0

if __name__ == '__main__':
    sys.exit(main())

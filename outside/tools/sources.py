"""sources.py - every source in the package and your Tribes clone, side by side, for a name: read them BEFORE deciding a layout, a
signature, a cast or a name (the project's rule: our own headers often already hold the retail form).

usage (from the package folder): python tools/sources.py WORD [WORD2 ...] [-n N] [--tribes DIR]
  WORD   a class, member, function or file name (whole word, case-sensitive); with several WORDs the lines holding the first are
         ranked by how many of the others they hold
  -n N   lines shown per source (default 8); each source says how many it leaves out
Sources, primary first: include/ (the project's headers: Tribes headers changed to their retail 1.000 form, and the headers of the
Starsiege-only classes), runs/*/code (the files of the runs), then tribes/darkstar and tribes/program (your clone).
Declarations and definitions (class/struct WORD, WORD(...) with a body or ';', a member WORD;) come before uses."""
import os, re, sys
PKG = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXT = ('.h', '.hpp', '.inl', '.cpp', '.c', '.asm')

def main():
    a = sys.argv[1:]
    n = int(a[a.index('-n') + 1]) if '-n' in a else 8
    tribes = a[a.index('--tribes') + 1] if '--tribes' in a else os.path.join(PKG, 'tribes')
    words = [x for i, x in enumerate(a) if not x.startswith('-') and (i == 0 or a[i - 1] not in ('-n', '--tribes'))]
    if not words: sys.exit(__doc__)
    w0 = re.compile(r'\b%s\b' % re.escape(words[0]))
    rest = [re.compile(r'\b%s\b' % re.escape(w)) for w in words[1:]]
    decl = re.compile(r'(\b(class|struct|enum|typedef|union)\s+%s\b)|(\b%s\s*\([^;]*\)\s*(const\s*)?[{;:]?\s*$)|(\b%s\s*;)'
                      % ((re.escape(words[0]),) * 3))
    for label, dirs in (('package', [os.path.join(PKG, 'include'), os.path.join(PKG, 'runs')]),
                        ('tribes', [os.path.join(tribes, 'darkstar'), os.path.join(tribes, 'program')])):
        hits = []
        for d in dirs:
            for dp, dn, fn in os.walk(d):
                dn.sort()
                for f in sorted(fn):
                    if not f.lower().endswith(EXT): continue
                    p = os.path.join(dp, f)
                    try: lines = open(p, encoding='latin-1').read().split('\n')
                    except OSError: continue
                    for k, l in enumerate(lines):
                        if w0.search(l):
                            score = (0 if decl.search(l) else 1, -sum(bool(r.search(l)) for r in rest))
                            hits.append((score, os.path.relpath(p, PKG), k + 1, l.strip()))
        hits.sort(key=lambda h: h[0])
        files = len({h[1] for h in hits})
        print('== %s: %d lines in %d files%s' % (label, len(hits), files, ' (%d shown; -n for more)' % min(n, len(hits)) if len(hits) > n else ''))
        for _, p, k, l in hits[:n]: print('   %s:%d  %s' % (p, k, l[:150]))

if __name__ == '__main__':
    main()

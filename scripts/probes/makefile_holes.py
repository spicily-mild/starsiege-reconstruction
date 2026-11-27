#!/usr/bin/env python3
"""Probe (2026-11-27): Tribes files that retail holds but no list shows, found by the Tribes makefiles' object order.

Why: itrcollision.cpp (9,508 B at retail 0x5fe430-0x600954) was queued as the Starsiege-only class run "Persistent::TaggedClass<ITRLighting>".
The file does not compile unchanged, so split_text.py anchored none of its functions and the class row before it took the range. The
Tribes makefile tribes/darkstar/Interior/makefile.mak links LOBJ = ... itrrender.obj itrcollision.obj itrmetrics.obj ..., and retail
holds itrrender and itrmetrics in that order with a hole of exactly that size between them. This probe does the same for every object
list of every Tribes makefile.

Method: each `NAME = a.obj b.obj ...` list of tribes/**/makefile*, *.mak (continuation lines joined). An object is PLACED when a swapped
file of that name has a verified text range (tables/split_verified.csv, partial files merged by name). For an object that is not placed,
take the nearest placed objects before and after it in the same list: if retail holds them in list order and unstarted code lies
between them, print the hole (the bytes are an upper bound for the file: other unplaced objects of the list share it, and a Starsiege-only
file may sit there too). A lead to check with blockmap.py and the Tribes source, then a row in tables/tribes_ranges.csv: not a file bound.

usage (repo root): python3 -I scripts/probes/makefile_holes.py [--min BYTES] [--gate] [--all]
  default: holes with at least --min (1000) unstarted bytes, from lists that pass the gate, each hole once (the tightest pair of
           neighbours over all lists), largest first; the last line says how many holes and lists were left out and why
  --all:   holes from every list   --gate: only the score
GATE (leave one out, truth = the swapped files): for every placed object with a placed object before and after it in its list, do the
neighbours enclose it in retail (end of the one before <= its start, its end <= start of the one after)? A list is used when it has at
least 3 such objects and 80% of them are enclosed. Score 2026-11-27 (one round): 63 makefiles, 27 object lists, 11 with a testable object;
119 objects, 105 enclosed by their placed neighbours (88.2%); 8 lists pass and are used. The game's own list (program/MAKEFILE.MAK
FEAR_SHELL) does not pass (Starsiege's program is another program): its holes show only with --all and are weaker leads.
Result 2026-11-27: one hole of 1,000 B or more from the lists that pass, itrcollision (9,508 B, now in tables/tribes_ranges.csv); four
smaller ones (ts_color 776 B at 0x62361c, grdmipmake 580 B at 0x5e3df0, ts_template 156 B, m_qsort 84 B). --all adds from the game's
list: 0x4c28e0-0x4c3c2c (3,860 B) between the swapped fearGuiIRCJoinControl and fearGuiIRCTextEdit, where Tribes has
fearGuiIRCActiveTextEdit, fearGuiIRCActiveTextFormat and FearGuiIRCView; 0x446ee4-0x448b18 (4,892 B) between turret and projectile
(Tribes: mine). Not proven: no hole but itrcollision was checked against the source."""
import csv, os, re, sys, collections, glob
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(ROOT); sys.path.insert(0, ROOT + '/scripts')
import gap_owner as G

def lists():
    out = []
    mk = [p for d, _, fs in os.walk('tribes') for p in (os.path.join(d, f) for f in fs) if re.search(r'(^makefile|\.mak$)', os.path.basename(p), re.I)]
    for p in sorted(mk):
        try: txt = open(p, encoding='latin-1').read()
        except OSError: continue
        txt = re.sub(r'\\\s*\n', ' ', txt)
        for m in re.finditer(r'^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*(.*)$', txt, re.M):
            objs = [G.base(re.sub(r'\.obj$', '.cpp', o, flags=re.I)) for o in re.findall(r'([A-Za-z0-9_.\-]+\.obj)\b', m.group(2), re.I)]
            objs = [o for i, o in enumerate(objs) if o not in objs[:i]]
            if len(objs) >= 3: out.append((p[len('tribes/'):], m.group(1), objs))
    return out

def verified():
    v = {}
    for r in csv.DictReader(open('tables/split_verified.csv')):
        if not r['text_start']: continue
        n = G.norm(G.base(r['file'])); a, b = int(r['text_start'], 16), int(r['text_end'], 16)
        v[n] = (min(v[n][0], a), max(v[n][1], b)) if n in v else (a, b)
    return v

def sources():
    s = collections.defaultdict(list)
    for d, _, fs in os.walk('tribes'):
        for f in fs:
            if f.lower().endswith(('.cpp', '.c', '.asm')): s[G.base(f)].append(os.path.join(d, f)[len('tribes/'):])
    return s

def main():
    mn = int(sys.argv[sys.argv.index('--min') + 1]) if '--min' in sys.argv else 1000
    L = lists(); V = verified(); SRC = sources(); _, st = G.load()
    placed = {G.base(t) for _, _, t, _ in G.placed()}
    good = []; tot = enc = 0; nl = 0
    for mkf, var, objs in L:
        pl = [(i, o) for i, o in enumerate(objs) if o in V]
        t = e = 0
        for k in range(1, len(pl) - 1):
            p, x, n = V[pl[k - 1][1]], V[pl[k][1]], V[pl[k + 1][1]]
            t += 1; e += p[1] <= x[0] and x[1] <= n[0]
        if t: nl += 1; tot += t; enc += e
        if t >= 3 and e >= 0.8 * t: good.append((mkf, var))
    print('gate (leave one out): %d lists with a testable object; %d objects, %d enclosed by their placed neighbours (%.1f%%); lists used (>= 3 objects, >= 80%%): %d of %d'
          % (nl, tot, enc, 100.0 * enc / max(tot, 1), len(good), len(L)))
    if '--gate' in sys.argv: return
    holes = {}; weak = 0
    for mkf, var, objs in L:
        ok = (mkf, var) in good
        pl = [i for i, o in enumerate(objs) if o in V]
        for a, b in zip(pl, pl[1:]):
            mid = [o for o in objs[a + 1:b] if o not in V]
            lo, hi = V[objs[a]][1], V[objs[b]][0]
            if not mid or hi <= lo: continue
            u = G.unstarted(st, lo, hi)
            if not u: continue
            if not ok and '--all' not in sys.argv: weak += 1; continue
            cur = holes.get(tuple(mid))
            if cur is None or hi - lo < cur[1] - cur[0]: holes[tuple(mid)] = (lo, hi, u, objs[a], objs[b], mkf, var)
    out = sorted(holes.items(), key=lambda kv: -kv[1][2]); cut = [x for x in out if x[1][2] < mn]
    print('%-19s %9s  %-44s %s' % ('retail hole', 'unstarted', 'unplaced objects of the list (Tribes source)', 'between (makefile, list)'))
    for mid, (lo, hi, u, pa, pb, mkf, var) in out:
        if u < mn: continue
        names = ', '.join('%s%s' % (o, '' if SRC.get(o) else ' (no source in tribes/)') + (' [in tribes_ranges.csv]' if o in placed else '') for o in mid)
        print('0x%x-0x%x %9d  %-44s %s .. %s (%s %s)' % (lo, hi, u, names[:120], pa, pb, mkf, var))
    print('left out: %d holes under --min %d B (%d B unstarted in them%s); %d holes from lists that miss the gate (--all shows them)'
          % (len(cut), mn, sum(x[1][2] for x in cut), ': ' + ', '.join('%s %d B at 0x%x' % ('+'.join(m), v[2], v[0]) for m, v in cut) if cut else '', weak))

if __name__ == '__main__': main()

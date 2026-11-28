#!/usr/bin/env python3
"""Map CPU-sample stacks of a running retail 1.000 client to retail functions and source files.

Input: the lab's sample-stack CSV (R-060 (6), made from a `wpr -start CPU` trace with tracerpt): one line per sample,
`FILETIME,thread id,ip, ret1, ret2, ...` (sampled IP first), plain or .gz, and the module list of the same trace
(`UnLoad|Load,FILETIME,base,size,"path"`). Untrusted data: run with `python3 -I`, paths as arguments.

    python3 -I scripts/sample_stacks.py STACKS.csv[.gz] IMAGES.csv [--thread TID] [--top N] [--from FILETIME --to FILETIME]

Prints: (1) samples per thread and the module of the sampled IP; (2) for the thread with the most exe frames (or
--thread): SELF = the retail function the sampled IP is in; CALLER = the innermost exe function of each sample (the
function that did the work or called out of the exe), with the module the sample landed in; INCLUSIVE = every exe
function on the stack, once per sample; the same by source file (tables/split_map.csv). Names from
tables/function_names_retail.csv (non-verified names are guesses). A return address is attributed to the function
it lies in. Left out and printed as counts: samples with no exe frame, exe frames outside every listed function.

Gate (2026-11-27, against the lab's own count in from_lab r060/README.md (6), its window 22:58:10-22:59:15):
threads 29456/20048/25468 = 25,805/7,937/4,293 samples there, 25,327/7,785/4,208 here (--from/--to on whole seconds:
within 2 %); the module shares of each thread and the first exe frames of thread 20048 (0x635181 13.1 %, 0x62C645
11.4 %, 0x62C6DB 11.0 % there; 13.3, 11.4, 11.0 % here by function) agree. One round. Result: docs/FRAME_PROFILE_R060.md.
Future uses: any later trace of the client or the server (another renderer, a loaded map, the server's "map lag").
"""
import bisect
import csv
import gzip
import os
import sys
from collections import Counter, defaultdict

HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def opener(p):
    return gzip.open(p, 'rt', encoding='utf-8', errors='replace') if p.endswith('.gz') else open(p, encoding='utf-8-sig', errors='replace')


def load_modules(p):
    mods = []
    for r in csv.reader(opener(p)):
        if len(r) < 5:
            continue
        try:
            base, size = int(r[2], 16), int(r[3], 16)
        except ValueError:
            continue
        mods.append((base, base + size, r[4].replace('\\', '/').split('/')[-1].lower()))
    return sorted(set(mods))


def load_funcs():
    out = []
    for r in csv.DictReader(open(os.path.join(HERE, 'tables', 'function_names_retail.csv'))):
        try:
            out.append((int(r['addr'], 16), int(r['size'] or 0), r['best_name'] or '', r.get('confidence', '')))
        except ValueError:
            pass
    out.sort()
    return out


def load_files():
    out = []
    p = os.path.join(HERE, 'tables', 'split_map.csv')
    for r in csv.DictReader(open(p)):
        if r['section'] != '.text':
            continue
        out.append((int(r['start'], 16), int(r['end'], 16), r['tu'] if not r['tu'].startswith('?') else r['tu'] + ' ' + r['note'][:40]))
    out.sort()
    return out


def main():
    a = sys.argv[1:]
    if len(a) < 2:
        sys.exit(__doc__)
    opt = {'--thread': None, '--top': '25', '--from': None, '--to': None}
    pos = []
    i = 0
    while i < len(a):
        if a[i] in opt:
            opt[a[i]] = a[i + 1]
            i += 2
        else:
            pos.append(a[i])
            i += 1
    top = int(opt['--top'])
    t0 = int(opt['--from']) if opt['--from'] else 0
    t1 = int(opt['--to']) if opt['--to'] else 1 << 63
    mods = load_modules(pos[1])
    exe = [m for m in mods if m[2].endswith('.exe')]
    if not exe:
        sys.exit('no .exe in the module list')
    eb, ee, ename = exe[0]
    delta = eb - 0x400000      # retail image base
    mstart = [m[0] for m in mods]

    def module(x):
        if x >= 0xFFFF000000000000:
            return 'kernel'
        k = bisect.bisect_right(mstart, x) - 1
        if k >= 0 and x < mods[k][1]:
            return 'exe' if mods[k][2] == ename else mods[k][2]
        return '?'

    funcs = load_funcs()
    fstart = [f[0] for f in funcs]

    def func(x):
        x -= delta
        k = bisect.bisect_right(fstart, x) - 1
        if k < 0:
            return None
        f = funcs[k]
        nxt = funcs[k + 1][0] if k + 1 < len(funcs) else f[0] + f[1]
        if x >= max(f[0] + f[1], nxt):
            return None
        return f

    files = load_files()
    flstart = [f[0] for f in files]

    def srcfile(x):
        k = bisect.bisect_right(flstart, x) - 1
        return files[k][2] if k >= 0 and x < files[k][1] else '(no split_map row)'

    samples = defaultdict(list)
    n = 0
    for line in opener(pos[0]):
        p = line.strip().split(',')
        if len(p) < 3:
            continue
        try:
            ft = int(p[0])
            st = [int(x, 16) for x in p[2:] if x.strip()]
        except ValueError:
            continue
        if not (t0 <= ft <= t1):
            continue
        samples[p[1].strip()].append(st)
        n += 1
    print('samples %d on %d threads; exe %s at 0x%x (retail addresses = address - 0x%x)' % (n, len(samples), ename, eb, delta))
    print('\n== threads: samples, share, module of the sampled IP, samples with an exe frame')
    best = None
    for tid, ss in sorted(samples.items(), key=lambda kv: -len(kv[1])):
        c = Counter(module(s[0]) for s in ss)
        we = sum(1 for s in ss if any(eb <= x < ee for x in s))
        if len(ss) * 200 >= n:
            print('  %-7s %6d %5.1f%%  exe-frame %6d  %s' % (tid, len(ss), 100.0 * len(ss) / n, we,
                  ', '.join('%s %.1f%%' % (m, 100.0 * v / len(ss)) for m, v in c.most_common(6))))
        if best is None or we > best[1]:
            best = (tid, we)
    tid = opt['--thread'] or best[0]
    ss = samples[tid]
    N = len(ss)
    print('\n== thread %s: %d samples' % (tid, N))
    selfc, callc, incl, site = Counter(), Counter(), Counter(), Counter()
    landed = defaultdict(Counter)
    fself, fcall, fincl = Counter(), Counter(), Counter()
    noexe = nofunc = 0
    names = {}

    def key(x):
        f = func(x)
        if f is None:
            return None
        names[f[0]] = f
        return f[0]

    for s in ss:
        ex = [x for x in s if eb <= x < ee]
        if not ex:
            noexe += 1
            continue
        k = key(ex[0])
        if k is None:
            nofunc += 1
            continue
        m = module(s[0])
        if m == 'exe':
            selfc[k] += 1
            fself[srcfile(k)] += 1
        callc[k] += 1
        fcall[srcfile(k)] += 1
        landed[k][m] += 1
        site[(k, ex[0] - delta, m)] += 1
        seen, seenf = set(), set()
        for x in ex:
            kk = key(x)
            if kk is None or kk in seen:
                continue
            seen.add(kk)
            incl[kk] += 1
            sf = srcfile(kk)
            if sf not in seenf:
                seenf.add(sf)
                fincl[sf] += 1
    print('   left out: %d samples with no exe frame, %d whose innermost exe frame is in no listed function' % (noexe, nofunc))

    def nm(k):
        f = names[k]
        return '0x%x %s%s  [%s]' % (k, f[2] or '(unnamed)', '' if f[3] in ('verified', '') else ' ?%s' % f[3], srcfile(k))

    def table(title, c, extra=None):
        print('\n-- %s (%% of the thread\'s %d samples)' % (title, N))
        for k, v in c.most_common(top):
            e = ''
            if extra:
                e = '   <- ' + ', '.join('%s %d' % mv for mv in extra[k].most_common(3))
            print('  %5.1f%% %6d  %s%s' % (100.0 * v / N, v, nm(k) if isinstance(k, int) else k, e))

    table('CALLER: innermost exe function (where the sample landed)', callc, landed)
    print('\n-- call sites: return address in the innermost exe function, module landed in')
    for (k, ra, m), v in site.most_common(top):
        if m != 'exe':
            print('  %5.1f%% %6d  ret 0x%x in 0x%x %s -> %s' % (100.0 * v / N, v, ra, k, names[k][2] or '(unnamed)', m))
    table('SELF: sampled IP inside the exe', selfc)
    table('INCLUSIVE: exe function anywhere on the stack', incl)
    table('by source file, innermost exe frame', fcall)
    table('by source file, self', fself)
    table('by source file, inclusive', fincl)


if __name__ == '__main__':
    main()

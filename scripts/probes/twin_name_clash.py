#!/usr/bin/env python3
"""Twin names against real classes and functions (probe, 2026-12-06, 192nd; an outside review doubted that a twin's inherited name is safe).

usage (repo root): python3 -I scripts/probes/twin_name_clash.py [--rows]
Reads only text (our recon sources, tables, tools/swaps.txt, work/retail_relink/x.map); no compile, no retail bytes.
Method: (1) every function defined at namespace level in recon/twins/int/code/*.cpp (namespaces tracked by brace depth; address = the
first 0x4-0x6a address of the // comment block above, else none) and every class they define members of; plus the names in
tables/function_names_recon.csv whose evidence says "twin". (2) the OTHER side = every recon source outside recon/twins (same parser,
comment address) plus the relink map (work/retail_relink/x.map, address = 0x401000 + section-1 offset, templates dropped), minus the
twin's own addresses. (3) FUNC-CLASH = the same qualified name + normalised argument list at an address the twin does not have;
OWNER-MISMATCH = the twin's class C is also a real class (code at other addresses) and the map names the twin's address as
something else (the twin is not that real class's member: a latent clash if the file were swapped); a twin whose real class owns the
address under that same name is "consistent" and only counted. (4) per clash: twin file in tools/swaps.txt (in the relink) or not, the map
address(es) of the name, the row of function_names_recon.csv at the twin's address.
CONTROLS: positive = the recorded collision of 0x50050c (class name SimGui::TSControl, taken from the note in
recon/twins/integrate_results.csv) must come out as FUNC-CLASH; negative = a twin class with a made-up name must come out clean.
Last line: RESULT: confirmed|refuted|partly|undecided (figures), then a line that counts everything left out, by reason.
Leaves out: in-class (inline) member bodies; functions in other sources that have no address comment and no map entry (counted);
argument normalisation is crude (parameter names dropped); a file-static function of the same name in two files is reported as a clash
although the linker never sees it (marked static-free only by hand).
GATE (2026-12-06, round 1 + one parser fix): controls positive (TSControl found at 0x5c7a48/0x5c7a10) and negative (made-up name clean) OK;\nresult partly: 0 FUNC-CLASH, 1 OWNER-MISMATCH (ComboPopUp, file not in the relink, bare name), 28 consistent, of 85 definitions / 60 classes.\nround 1 had one false FUNC-CLASH (a C runtime stricmp declaration read as a definition), removed by the parser fix. Report:\nrecon/notes/reports/toolfin_twin_names_2026-12-06.md. Reproduce: python3 -I scripts/probes/twin_name_clash.py"""
import os, re, sys, glob, csv, subprocess
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(ROOT)
HEX = re.compile(r'0x([4-6][0-9a-fA-F]{5})\b')
DEFRE = re.compile(r'^(?!\s)(?!//|#|typedef|struct\b|class\b|union\b|enum\b|extern\b|return\b|if\b|else\b|for\b|while\b|switch\b|namespace\b|template\b)'
                   r'[^;{}()=]*?([A-Za-z_~][\w:~]*)\s*\(')
left = {}
def drop(why): left[why] = left.get(why, 0) + 1

def strip(text):
    text = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), text, flags=re.S)
    out = []
    for ln in text.split('\n'):
        ln = re.sub(r'"(\\.|[^"\\])*"', '""', ln)
        ln = re.sub(r"'(\\.|[^'\\])'", "' '", ln)
        out.append(ln)
    return out

def normargs(a):
    a = a.strip()
    if a in ('', 'void'): return ''
    ps, depth, cur = [], 0, ''
    for ch in a:
        if ch in '(<': depth += 1
        if ch in ')>': depth -= 1
        if ch == ',' and depth == 0: ps.append(cur); cur = ''
        else: cur += ch
    ps.append(cur); res = []
    for p in ps:
        p = re.sub(r'=.*', '', p).strip()
        p = re.sub(r'\b(const|struct|class|unsigned)\b', lambda m: m.group(1) if m.group(1) in ('const', 'unsigned') else '', p)
        m = re.match(r'^(.*?[\w>&*\s])\s*([A-Za-z_]\w*)$', p)
        if m and re.search(r'[&*]|\s', m.group(1).strip()) : p = m.group(1)
        res.append(re.sub(r'\s+', '', p))
    return ','.join(res)

def map_args(a):
    return ','.join(re.sub(r'\s+', '', x) for x in re.sub(r'\bvoid\b', '', a).split(',')) if a.strip() not in ('', 'void') else ''

def parse(path):
    """-> (defs [(fq, args, addr|None)], classes set of fq names with a body, classes with member defs)"""
    raw = open(path, errors='replace').read()
    lines = strip(raw); orig = raw.split('\n')
    ns, depth, defs, classes = [], 0, [], set()
    pending_ns = None
    for i, ln in enumerate(lines):
        if depth == (ns[-1][1] + 1 if ns else 0):
            m = re.match(r'^\s*namespace\s+(\w+)', ln)
            if m: pending_ns = m.group(1)
            mc = re.match(r'^\s*(?:class|struct)\s+(\w+)\s*(?::[^{;]*)?(\{|$)', ln)
            if mc and (mc.group(2) == '{' or (i + 1 < len(lines) and lines[i+1].lstrip().startswith('{'))):
                classes.add('::'.join([n for n, _ in ns] + [mc.group(1)]))
            md = DEFRE.match(ln)
            if md and not ln.startswith(' '):
                name = md.group(1)
                j, par, k = i, 0, ln.index(name) + len(name)
                buf = ''; started = False; jj = i; kk = k
                while jj < len(lines) and jj < i + 12:
                    seg = lines[jj][kk:] if jj == i else lines[jj]
                    for ch in seg:
                        if ch == '(': par += 1; started = True
                        if started: buf += ch
                        if ch == ')': par -= 1
                        if started and par == 0: break
                    if started and par == 0: break
                    buf += ' '; jj += 1; kk = 0
                args = buf[1:-1] if len(buf) >= 2 else ''
                tail = lines[jj][lines[jj].rfind(')') + 1:] if jj < len(lines) else ''
                nxt = lines[jj+1].lstrip() if jj + 1 < len(lines) else ''
                ts = tail.strip()
                if ts.startswith(';') or ts.startswith(',') or (not ts and not nxt.startswith('{')) or (ts and not re.match(r'^(const\s*)?(\{|:)', ts) and not nxt.startswith('{')):
                    drop('declaration or call, not a definition')
                else:
                    # body follows: comment block above
                    addr = None; k2 = i - 1
                    blk = []
                    while k2 >= 0 and (orig[k2].strip() == '' or orig[k2].lstrip().startswith('//')):
                        blk.append(orig[k2]); k2 -= 1
                        if len(blk) > 14: break
                    for b in reversed(blk):
                        h = HEX.search(b)
                        if h: addr = int(h.group(1), 16); break
                    defs.append(('::'.join([n for n, _ in ns] + [name]) if not name.startswith('::') else name,
                                 normargs(args), addr, name))
        for ch in ln:
            if ch == '{':
                depth += 1
                if pending_ns: ns.append((pending_ns, depth - 1)); pending_ns = None
            elif ch == '}':
                depth -= 1
                while ns and depth <= ns[-1][1]: ns.pop()
    return defs, classes

def load_map():
    syms = {}
    for ln in open('work/retail_relink/x.map', errors='replace'):
        m = re.match(r'^\s*(?:\d+:)?\s*0001:([0-9A-F]{8})\s+(.+?)\s*$', ln)
        if not m: continue
        nm = re.sub(r'\s*(__fastcall|__cdecl|__stdcall)\s*$', '', m.group(2))
        if 'Persistent::TaggedClass' in nm or '(' not in nm: drop('map: template or data symbol'); continue
        mm = re.match(r'^(.*?)\((.*)\)\s*(const)?$', nm)
        if not mm: drop('map: no argument list'); continue
        fq, args = mm.group(1), mm.group(2)
        syms.setdefault((fq, map_args(args)), set()).add(0x401000 + int(m.group(1), 16))
    return syms

def check(fq, args, addrs, others, mp, ownfiles=()):
    """other-side addresses for the same qualified name and args, excluding the twin's own addresses"""
    a = set(mp.get((fq, args), set())) | set(others.get((fq, args), set()))
    short = fq.split('::')
    # the twin file may write a name without its namespace; match on a suffix too
    for (f, ag), s in list(mp.items()) + list(others.items()):
        if ag == args and f != fq and f.endswith('::' + fq): a |= s
    return a - set(addrs)

def main():
    rows = '--rows' in sys.argv
    mp = load_map()
    # other sources
    others, ocls, nodef_addr = {}, set(), 0
    files = [f for f in glob.glob('recon/**/*.cpp', recursive=True) if not f.startswith('recon/twins/')]
    hdrs = glob.glob('recon/include/**/*.h', recursive=True)
    for f in files:
        d, c = parse(f); ocls |= c
        for fq, a, ad, _ in d:
            if ad is None: nodef_addr += 1; continue
            others.setdefault((fq, a), set()).add(ad)
    for f in hdrs:
        d, c = parse(f); ocls |= c
    hcls_bare = {c.split('::')[-1] for c in ocls}
    drop('other sources: definition without an address comment (map used instead)') if False else None
    # twins
    swaps = set(re.findall(r'^recon/twins/int/code/(\S+\.cpp)', open('tools/swaps.txt').read(), re.M))
    names = {}
    for r in csv.reader(open('tables/function_names_recon.csv')):
        if len(r) >= 2 and r[0].startswith('0x'): names.setdefault(int(r[0], 16), []).append(r)
    twin_defs = []
    tfiles = sorted(glob.glob('recon/twins/int/code/*.cpp'))
    for f in tfiles:
        d, c = parse(f)
        base = os.path.basename(f)
        fa = re.search(r'_([0-9a-f]{6})(?:\.\w+)?\.cpp$', base)
        for fq, a, ad, raw in d:
            if ad is None and fa and len(d) == 1: ad = int(fa.group(1), 16)
            if ad is None: drop('twin definition without an address'); continue
            twin_defs.append((fq, a, ad, base, base in swaps))
    nfun = len(twin_defs)
    # per class: twin addresses
    tcls = {}
    for fq, a, ad, base, insw in twin_defs:
        if '::' in fq: tcls.setdefault(fq.rsplit('::', 1)[0], set()).add(ad)
    alltw = {ad for _, _, ad, _, _ in twin_defs}
    # csv twin rows
    csvn = []
    for ad, rs in names.items():
        for r in rs:
            if len(r) > 3 and re.search(r'\btwin\b', r[3], re.I) and not re.search(r'twin name .* was a wrong guess', r[3]): csvn.append((ad, r[1]))
    print('twin files %d (%d active in tools/swaps.txt), twin definitions %d, twin classes with members %d, csv rows saying twin %d'
          % (len(tfiles), len(swaps & {os.path.basename(f) for f in tfiles}), nfun, len(tcls), len(csvn)))
    print('%-5s %-42s %-9s %-9s %-34s %-7s %s' % ('kind', 'name', 'twin', 'other', 'twin file', 'relink', 'csv row at twin addr'))
    clashes = []
    seen = set()
    def tablerow(ad, nm):
        return ';'.join(r[1] for r in names.get(ad, [])) or '-'
    for fq, a, ad, base, insw in twin_defs:
        o = check(fq, a, [ad], others, mp)
        if o and (fq, a, ad, base) not in seen:
            seen.add((fq, a, ad, base))
            clashes.append(('FUNC', fq + '(' + a + ')', ad, sorted(o), base, insw, tablerow(ad, fq)))
    # classes: a twin class that is also a real class (code at other addresses); is the twin's address named by the map as that class?
    byaddr = {}
    for (f, ag), st in mp.items():
        for x in st: byaddr.setdefault(x, set()).add(f)
    superseded = set(re.findall(r'^#.*recon/twins/int/code/(\S+\.cpp)', open('tools/swaps.txt').read(), re.M))
    def status(base): return 'active' if base in swaps else ('parked' if base in superseded else 'no')
    shares, consistent = [], 0
    for c, tad in sorted(tcls.items()):
        oth = set()
        for (f, ag), s in list(mp.items()) + list(others.items()):
            o = f.rsplit('::', 1)[0] if '::' in f else None
            if o and (o == c or o.endswith('::' + c) or c.endswith('::' + o)): oth |= s
        oth -= alltw
        if not oth: continue
        for fq, a, ad, base, insw in twin_defs:
            if fq.rsplit('::', 1)[0] != c: continue
            here = byaddr.get(ad, set())
            if any(h == fq or h.endswith('::' + fq) or fq.endswith('::' + h) for h in here): consistent += 1; continue
            shares.append(('OWNER', c, ad, sorted(oth)[:3], base, status(base), tablerow(ad, c) + ' | map here: ' + (','.join(sorted(here))[:50] or '-')))
    clashes = [(k, nm, ad, o, b, status(b), tr) for k, nm, ad, o, b, _, tr in clashes]
    for k, nm, ad, o, base, st, tr in clashes + shares:
        print('%-5s %-42s %-9s %-9s %-34s %-7s %s' % (k, nm[:42], hex(ad), ','.join(hex(x) for x in o[:2]), base, st, tr[:90]))
    print('twin definitions whose class is a real class and the map names that very address with that name: %d (consistent, not a clash)' % consistent)
    # csv rows: same name at another address
    csvhit = 0
    for ad, nm in csvn:
        if '::' not in nm: continue
        o = {x for (f, ag), s in list(mp.items()) + list(others.items()) if f == nm for x in s} - {ad}
        if o: csvhit += 1; print('CSV   %-42s %-9s %-9s (csv row, source says twin)' % (nm[:42], hex(ad), ','.join(hex(x) for x in sorted(o)[:2])))
    # controls
    note = [r for r in csv.reader(open('recon/twins/integrate_results.csv')) if r[0] == '0x50050c'][0][5]
    cname = re.search(r'class name (\S+) collided', note).group(1)
    pos = check(cname + '::inspectRead', 'Inspect*', [0x50050c], others, mp)
    posc = check(cname + '::inspectWrite', 'Inspect*', [0x500538], others, mp)
    ok_pos = bool(pos) and bool(posc)
    neg = check('SimGui::HudButtonZq9x::inspectRead', 'Inspect*', [0x50abec], others, mp)
    negc = [1 for (f, ag), s in list(mp.items()) + list(others.items()) if f.rsplit('::', 1)[0] == 'SimGui::HudButtonZq9x']
    ok_neg = not neg and not negc
    print('CONTROL positive: %s (from the history note) inspectRead/inspectWrite found elsewhere at %s / %s: %s'
          % (cname, ','.join(hex(x) for x in sorted(pos)), ','.join(hex(x) for x in sorted(posc)), 'OK' if ok_pos else 'FAILED'))
    print('CONTROL negative: SimGui::HudButtonZq9x clean: %s' % ('OK' if ok_neg else 'FAILED'))
    nf = len(clashes); ns_ = len(shares)
    if not (ok_pos and ok_neg): res = 'undecided (controls failed)'
    elif nf: res = 'confirmed (%d FUNC-CLASH, %d OWNER-MISMATCH, %d csv rows, of %d definitions / %d classes)' % (nf, ns_, csvhit, nfun, len(tcls))
    elif ns_ or csvhit: res = 'partly (0 FUNC-CLASH, %d OWNER-MISMATCH, %d csv rows, of %d definitions / %d classes)' % (ns_, csvhit, nfun, len(tcls))
    else: res = 'refuted (0 clashes of %d definitions / %d classes)' % (nfun, len(tcls))
    print('RESULT: ' + res)
    print('left out: %s; other-source definitions without an address comment: %d (not compared by address, only by the map)'
          % ('; '.join('%s %d' % (k, v) for k, v in sorted(left.items())) or 'nothing dropped', nodef_addr))
main()

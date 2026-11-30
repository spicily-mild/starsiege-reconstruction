#!/usr/bin/env python3
"""Names carried over from pre-release texts (WORK_PACKAGES 4a, 2026-11-24 item; made 2026-11-30, 123rd session). Standard library.

usage (repo root): python3 -I scripts/prerelease_names.py [--tsv PATH] [--write] [--all]
  --tsv P   the archive's strings table (default /mnt/c/starsiege_exchange/from_archive/docs/R050_strings_by_build.tsv)
  --write   tables/prerelease_names.csv (one row per text: name, build, pre-release function, retail candidate, evidence)
  --all     print rows without a retail candidate too

What it does: takes the texts of kind assert_like/text that retail 1.000 lacks and that start with a function name
(`Attack::process %s:%i`, `parseOrder: ...`, `SetHercOwner: ...`). For each, in the LAST build that holds the text:
  1. the string's address, and every `push imm32` / `mov reg, imm32` in the code that names it (the use site);
  2. the enclosing function: the nearest call target (E8 rel32) at or before the site; its end is the next call target
     (a heuristic: functions reached only by vtables are missed; the row says how far the site is from the start);
  3. the function's OTHER string references (imm32 into a data section, printable, >= 4 chars) and which of them retail 1.000 has;
  4. in retail: the functions (tables/function_names_retail.csv starts) that reference those same strings; the candidate is the
     retail function that holds the most of them (ties listed). No anchor string = no candidate (callee matching is round 2).
A candidate is a GUESS for the name; the text and build are the evidence. Nothing is written to function_names_retail.csv here.

Gate (known truth, 2026-11-30): texts of console commands, whose retail home is the plugin's consoleCallback (or HercPlugin::parseOrder):
14 of 23 names right (inventory* x5 -> DatPlugin::consoleCallback, SetHercOwner/SetTurretOwner -> HercPlugin::consoleCallback, defineKey ->
SimInputPlugin, resetUpdateRegion -> GFXPlugin, loadTagDictionary/newObject -> SimGame, orderFormation/orderSpeed/parseOrder ->
HercPlugin::parseOrder); the 9 misses (getPosition, play/stopAnimSequence, cycleCamera, loadMission, setTerrainVisibility, simTreeReg* x2,
IsEqualIP) all have a use site more than 1,300 B past the guessed start: a function reached only by a vtable was merged into the one
before it. Trust a candidate only when site_offset is small; check the rest by vtable slot or call position.
Round 2 (by hand, 2026-11-30; stop rule reached, two rounds): new names from the three non-console texts, each checked in the pre-release
exe: Attack::process -> 0x4ace84 Vehicle::OrderAttack::process (0249 slot 1 of the class's vtable holds the text, one function with
one ret: 0.6); ManeuverEvaluation -> 0x4ad060 (0249 0x49b0fc is called from that slot and placed after it, as in retail: 0.4);
ChatScheduler::updateChannel -> 0x558b9c (same call shape in 0230: 0.4). Left: the 0249 comm/TAPI texts (no retail code: the modem
layer is absent in 1.000), TedPlugin 0064 texts (tool commands), Console::export, StaticShape (0064 code with no anchor)."""
import sys, os, re, csv, struct, bisect, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TSV = '/mnt/c/starsiege_exchange/from_archive/docs/R050_strings_by_build.tsv'
SKIP = {'error', 'warning', 'usage', 'note', 'unable', 'cannot', 'could', 'failed', 'loading', 'invalid', 'return', 'client', 'server'}
LEAD = re.compile(r'^\s*([A-Za-z_][A-Za-z0-9_]*(?:::[A-Za-z_~][A-Za-z0-9_]*)?)\s*(?:\(\)|:|\s%|\s-)')

def exe_path(b):
    return os.path.join(ROOT, 'data/patches/out/1003/Starsiege.exe') if b == '1003' else os.path.join(ROOT, 'data/builds/Starsiege_%s.exe' % b)

class PE:
    def __init__(self, path):
        d = self.d = open(path, 'rb').read()
        pe = struct.unpack_from('<I', d, 0x3c)[0]
        nsec = struct.unpack_from('<H', d, pe + 6)[0]; opt = struct.unpack_from('<H', d, pe + 20)[0]
        self.base = struct.unpack_from('<I', d, pe + 24 + 28)[0]
        self.secs = []
        for i in range(nsec):
            o = pe + 24 + opt + 40 * i
            name = d[o:o + 8].rstrip(b'\0').decode('latin-1'); vsz, va, rsz, raw, _, _, _, _, ch = struct.unpack_from('<IIIIIIHHI', d, o + 8)
            self.secs.append((name, self.base + va, max(vsz, rsz), raw, rsz, ch))
        self.code = [s for s in self.secs if s[5] & 0x20]
        self.data = [s for s in self.secs if not (s[5] & 0x20) and s[5] & 0x40]
    def off(self, va):
        for n, a, sz, raw, rsz, ch in self.secs:
            if a <= va < a + rsz: return raw + va - a
        return None
    def cstr(self, va):
        o = self.off(va)
        if o is None: return None
        e = self.d.find(b'\0', o, o + 400)
        if e < 0: return None
        s = self.d[o:e]
        if len(s) < 4 or any(c < 0x20 and c not in (9, 10, 13) or c > 0x7e for c in s): return None
        return s.decode('latin-1')
    def find_str(self, s):
        b = s.encode('latin-1') + b'\0'; out = []
        for n, a, sz, raw, rsz, ch in self.data:
            i = self.d.find(b, raw, raw + rsz)
            while i >= 0:
                if i == raw or self.d[i - 1] == 0: out.append(a + i - raw)
                i = self.d.find(b, i + 1, raw + rsz)
        return out
    def scan(self):
        """-> call targets (sorted), and {imm32 -> [site]} for push imm32 / mov r32, imm32 into a data section"""
        tg = set(); refs = collections.defaultdict(list)
        dl = [(a, a + rsz) for n, a, sz, raw, rsz, ch in self.data]
        for n, a, sz, raw, rsz, ch in self.code:
            d = self.d[raw:raw + rsz]; lo, hi = a, a + rsz
            for i in range(len(d) - 5):
                op = d[i]
                if op == 0xe8:
                    t = (a + i + 5 + struct.unpack_from('<i', d, i + 1)[0]) & 0xffffffff
                    if lo <= t < hi: tg.add(t)
                elif op == 0x68 or 0xb8 <= op <= 0xbf:
                    v = struct.unpack_from('<I', d, i + 1)[0]
                    if any(x <= v < y for x, y in dl): refs[v].append(a + i)
        return sorted(tg), refs

def texts(tsv):
    for r in csv.DictReader(open(tsv, encoding='utf-8', errors='replace'), delimiter='\t'):
        if r['in_retail'] != '0' or r['kind'] not in ('assert_like', 'text'): continue
        m = LEAD.match(r['string'])
        if not m: continue
        w = m.group(1)
        if len(w) < 5 or w.lower() in SKIP or ('::' not in w and not re.search(r'[a-z][A-Z]', w)): continue
        yield w, r['string'], r['last_build']

def main():
    a = sys.argv[1:]
    tsv = a[a.index('--tsv') + 1] if '--tsv' in a else TSV
    rows = list(texts(tsv))
    print('%d texts start with a function name (kinds assert_like/text, not in retail 1.000)' % len(rows))
    cache = {}
    def load(b):
        if b not in cache:
            p = PE(exe_path(b)); cache[b] = (p,) + p.scan()
        return cache[b]
    R, _rt, rrefs = load('1000_retail')
    starts = []
    for r in csv.DictReader(open(ROOT + '/tables/function_names_retail.csv', newline='')):
        starts.append((int(r['addr'], 16), int(r['size'] or 0), r['best_name']))
    starts.sort(); sa = [s[0] for s in starts]
    def rfunc(site):
        i = bisect.bisect_right(sa, site) - 1
        return starts[i] if i >= 0 and site < starts[i][0] + max(starts[i][1], 1) else None
    out = []
    for name, text, build in rows:
        P, tg, refs = load(build)
        sv = P.find_str(text.encode('latin-1', 'replace').decode('latin-1'))
        sites = [s for v in sv for s in refs.get(v, [])]
        if not sites:
            out.append((name, build, text, '', '', 0, '', '', 'string not referenced by push/mov imm32')); continue
        site = sites[0]; i = bisect.bisect_right(tg, site) - 1
        fs = tg[i] if i >= 0 else site; fe = tg[i + 1] if i + 1 < len(tg) else site + 1
        others = sorted({v for v, ss in refs.items() for s in ss if fs <= s < fe} - set(sv))
        anchors = []; votes = collections.Counter()
        for v in others:
            s = P.cstr(v)
            if not s: continue
            rv = R.find_str(s)
            fn = {rfunc(x) for v2 in rv for x in rrefs.get(v2, [])} - {None}
            if rv: anchors.append((s, len(fn)))
            for f in fn: votes[f] += 1.0 / len(fn)        # a string used by many functions weighs less
        if votes:
            best = votes.most_common(3); top = best[0]
            cand = '0x%x' % top[0][0]; cname = top[0][2]; score = '%.2f' % top[1]
            ties = ' '.join('0x%x(%.2f)' % (f[0], v) for f, v in best[1:])
        else:
            cand = cname = score = ties = ''
        out.append((name, build, text, '0x%x' % fs, '0x%x' % site, site - fs, cand, cname,
                    'anchors %d of %d strings in retail; score %s; next %s; e.g. %s' % (len(anchors), len(others), score, ties or '-',
                     '; '.join(repr(s[:40]) for s, n in anchors[:3]))))
    shown = 0
    for o in out:
        if not o[6] and '--all' not in a: continue
        shown += 1
        print('%-28s %-4s fn %-9s site+%-5s retail %-9s %-30s %s' % (o[0][:28], o[1][:4], o[3], o[5], o[6], (o[7] or '?')[:30], o[8][:120]))
    print('%d of %d texts have a retail candidate (left out: %d without one; --all prints them)' % (sum(1 for o in out if o[6]), len(out),
          sum(1 for o in out if not o[6])))
    if '--write' in a:
        p = ROOT + '/tables/prerelease_names.csv'
        with open(p, 'w', newline='') as f:
            w = csv.writer(f); w.writerow(['name', 'last_build', 'text', 'prerelease_func', 'use_site', 'site_offset',
                                           'retail_candidate', 'retail_name_now', 'evidence'])
            for o in out: w.writerow(o)
        print('written', p)

if __name__ == '__main__':
    main()

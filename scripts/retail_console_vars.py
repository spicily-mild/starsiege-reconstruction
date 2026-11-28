#!/usr/bin/env python3
"""Console variables the retail 1.000 exe names itself: which code touches each, and which of them no script and no lab run knows.

usage (repo root): .venv/bin/python -I scripts/retail_console_vars.py [--score] [--list] [--exe PATH] [--exchange DIR]
  (no option)  writes tables/console_vars_retail.csv and prints the summary
  --score      the gate (below), no table written
  --list       also print the rows that are in no script and no lab table (one line each)
  --range LO:HI  also print the rows whose referencing function lies in that retail range (a class run: skill starsiege-only step 8a)
Column `role` (what the EXE does with the name, from the accesses found): `switch` = the exe reads or binds it and never sets it
(someone else must set it: a script, a prefs file, the console), `output` = the exe sets it and never reads it (a value for
scripts), `internal` = the exe sets and reads it (state passed between its own dialogs), `unresolved` = only calls we could not
name or a data table; `switch?`/`output?` = so far as the named accesses go, but one access is unnamed; `family` = a numbered or
Sort/SortInc member of a stem that is a row itself (the exe builds those names at run time to set them). A role is a reading of
the accesses found, not a proven fact.
Column `code_state`: the status of the referencing functions in tables/match_status.csv (`matching` = byte-exact in our relink, so
what the code does with the value is known; `unstarted` = not reconstructed: a game run could name something there).
Column `tribes_files`: in how many files of the Tribes tree (source and scripts) the name is written; empty = Starsiege only.

What it does. Every whole NUL-terminated string of the exe that is a variable name (`$name`, `$Space::name`) is looked up in the
relocation table: a relocation whose dword is the string's address (or address + 1, the name without `$`) is a reference. A
reference in code is placed in its function (tables/function_names_retail.csv, match_status.csv), and the next `call` after it
within 12 instructions names the access: CMDConsole::getBoolVariable -> `getBool`, setVariable -> `set`, addVariable -> `add`
(the exe binds a C++ variable to the name: scripts and code both see it), any other callee -> `call:<name or address>`. A reference
from data (a table of names) is `data:<address>`; who walks that table is NOT worked out here.
Crossed with: tables/from_scripting_console_vars.csv (uses in the script corpus), tables/from_lab_var_defaults*.csv (the lab's
start-up sweep: its list was the script corpus's list, so a name no script uses was never swept), and every lab table and
docs/EXCHANGE_REQUESTS.md (is the name written there at all).

What it leaves out (printed in the summary, never silently): names that are only the tail of a longer string (script text the
exe evaluates), names built at run time (sprintf of a prefix: `$client::GFLAction%d`; the prefix rows have kind `call:` to a
formatter or no reference), variables without `$` in the string, and strings with no relocation to them (dead, or reached by
pointer arithmetic). A row says what the code does with a NAME; whether the game reads the VALUE anywhere that matters is the
lab's question (request R-059).

Gate (owner rule: scored against a known truth before anything relies on it). Truth = the calls
`...->(get|set|add|remove)(Bool|Int|Float)?Variable("$name" ...)` in the recon files that are in the relink (tools/swaps.txt:
their bytes are retail's): each (name, access) pair must be in the table with that access, in a function of that file's range.
Score (2026-11-25): round 1 188 of 200; round 2 (a name part may start with a digit; a `jmp` to a shared call is followed; calls
under `#ifdef DEBUG` are not truth) **190 of 193**. The three misses are the set calls of `$IRCMsg::Editing/EditPort/EditServer`
in OptionsDelegate::onMessage (0x5386e4): they read `call:none`, so their rows say `switch?` where `internal` is true. Two rounds
used: not tuned further. `$Gui::DebugAI` (read by hand for R-054) comes out as getBool in 0x51ca50."""
import bisect, collections, csv, glob, os, re, struct, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
try: import capstone                    # plain python3 has no capstone: run this tool again under .venv (2026-11-28)
except ImportError:
    import os as _os, sys as _sys
    _d = _os.path.dirname(_os.path.abspath(__file__)); _v = [p for p in (_d + '/../.venv/bin/python', _d + '/../../.venv/bin/python') if _os.path.exists(p)]
    if not _v or _sys.prefix != _sys.base_prefix: raise
    _os.execv(_v[0], [_v[0]] + (['-I'] if _sys.flags.isolated else []) + _sys.argv)
import calibrate as c, capstone

argv = sys.argv[1:]
EXE = argv[argv.index('--exe') + 1] if '--exe' in argv else c.EXE
OUT = ROOT + '/tables/console_vars_retail.csv'
X = argv[argv.index('--exchange') + 1] if '--exchange' in argv else '/mnt/c/starsiege_exchange'
NAME = rb'\$[A-Za-z_][A-Za-z0-9_]*(?:::[A-Za-z0-9_]+)*'   # a part after :: may start with a digit ($pref::3DCardType)
LOOK = 12                                             # instructions searched for the call after a reference

def sections(d):
    pe = struct.unpack_from('<I', d, 0x3c)[0]; n = struct.unpack_from('<H', d, pe + 6)[0]
    opt = struct.unpack_from('<H', d, pe + 20)[0]; ib = struct.unpack_from('<I', d, pe + 52)[0]
    secs = []
    for i in range(n):
        o = pe + 24 + opt + 40 * i
        vs, va, rs, rp = struct.unpack_from('<IIII', d, o + 8)
        secs.append((d[o:o + 8].rstrip(b'\0').decode(), ib + va, min(vs, rs), rp, struct.unpack_from('<I', d, o + 36)[0]))
    rel_rva, rel_size = struct.unpack_from('<II', d, pe + 24 + 96 + 5 * 8)
    return ib, secs, rel_rva, rel_size

def relocs(d, ib, secs, rva, size):
    """every HIGHLOW fixup: (address of the dword, the dword)"""
    def off(va):
        for _, b, sz, rp, _ in secs:
            if b <= va < b + sz: return rp + va - b
        return None
    o = off(ib + rva); end = o + size
    while o < end:
        page, blk = struct.unpack_from('<II', d, o)
        if blk < 8: break
        for k in range(o + 8, o + blk, 2):
            e = struct.unpack_from('<H', d, k)[0]
            if e >> 12 == 3:
                va = ib + page + (e & 0xfff); fo = off(va)
                if fo is not None and fo + 4 <= len(d): yield va, struct.unpack_from('<I', d, fo)[0]
        o += blk

def load_funcs():
    funcs = {}
    for r in csv.DictReader(open(ROOT + '/tables/function_names_retail.csv')):
        funcs[int(r['addr'], 16)] = [int(r['size'] or 0), r['best_name']]
    for r in csv.DictReader(open(ROOT + '/tables/match_status.csv')):
        a = int(r['addr'], 16); f = funcs.setdefault(a, [int(r['size'] or 0), ''])
        if r['name'] and not f[1]: f[1] = r['name']
    return funcs

def access(name, target):
    m = re.search(r'(?:CMDConsole|Console)::(get|set|add|remove)(Bool|Int|Float)?Variable$', name or '')
    if m: return m.group(1) + (m.group(2) or '')
    return 'call:' + (name or '%#x' % target if target else 'indirect')

def build(d):
    ib, secs, rel_rva, rel_size = sections(d)
    code = [(b, b + sz) for n, b, sz, rp, ch in secs if ch & 0x20]
    def in_code(a): return any(lo <= a < hi for lo, hi in code)
    def fo2va(fo):
        for _, b, sz, rp, _ in secs:
            if rp <= fo < rp + sz: return b + fo - rp
        return None
    whole, tails = {}, collections.Counter()
    for m in re.finditer(NAME + rb'(?=\x00)', d):
        va = fo2va(m.start())
        if va is None or in_code(va): continue
        if m.start() and d[m.start() - 1] != 0: tails[m.group(0).decode()] += 1; continue
        whole.setdefault(va, m.group(0).decode())
    byaddr = dict(whole); byaddr.update({va + 1: n for va, n in whole.items()})
    sites = collections.defaultdict(list)
    for site, val in relocs(d, ib, secs, rel_rva, rel_size):
        if val in byaddr: sites[byaddr[val]].append(site)
    funcs = load_funcs(); starts = sorted(funcs)
    units = sorted((int(r['start'], 16), int(r['end'], 16), r['tu']) for r in csv.DictReader(open(ROOT + '/tables/split_map.csv')) if r['section'] == '.text')
    ustart = [u[0] for u in units]
    def unit(a):
        i = bisect.bisect(ustart, a) - 1
        return units[i][2] if i >= 0 and a < units[i][1] else ''
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); exe = (d, [(b, sz, rp) for _, b, sz, rp, _ in secs]); dis = {}
    rows = {}
    for va, name in sorted(whole.items(), key=lambda kv: kv[1].lower()):
        row = rows.setdefault(name, dict(name=name, addrs=[], refs=[]))    # the same name can sit in several string pools
        row['addrs'].append(va)
    for name, row in rows.items():
        for site in sorted(sites.get(name, [])):
            if not in_code(site): row['refs'].append(('data:%#x' % site, 0, '', '')); continue
            i = bisect.bisect(starts, site) - 1; f = starts[i] if i >= 0 else 0
            size = funcs[f][0] if f else 0
            if not f or not size or site >= f + size: row['refs'].append(('code:%#x (in no function of the table)' % site, 0, '', '')); continue
            if f not in dis: dis[f] = list(md.disasm_lite(c.retail_bytes(exe, f, size), f))
            ins = dis[f]; k = next((j for j, (a, sz, mn, ops) in enumerate(ins) if a <= site < a + sz), None)
            kind = 'call:none'
            if k is not None:
                at = {a: j for j, (a, sz, mn, ops) in enumerate(ins)}; j = k + 1
                for _ in range(LOOK):
                    if j >= len(ins): break
                    a, sz, mn, ops = ins[j]; direct = re.fullmatch(r'0x[0-9a-f]+', ops)
                    if mn == 'call':
                        t = int(ops, 16) if direct else 0
                        kind = access(funcs.get(t, [0, ''])[1], t); break
                    if mn == 'ret': break
                    if mn == 'jmp':                   # two branches that end alike share one call (the if/else of optionsDelegate:
                        if not direct or int(ops, 16) not in at: break    # push the name, jmp to the common tail): follow it
                        j = at[int(ops, 16)]; continue
                    j += 1
            row['refs'].append((kind, f, funcs[f][1], unit(f)))
    return rows, tails

def crosses():
    scr = collections.defaultdict(collections.Counter)
    for r in csv.DictReader(open(ROOT + '/tables/from_scripting_console_vars.csv', encoding='utf-8', errors='replace')):
        scr[r['name'].strip().lower()][r['set_or_read'].strip() or '?'] += 1
    lab = {}
    for f in ('from_lab_var_defaults.csv', 'from_lab_var_defaults_client.csv', 'from_lab_var_defaults_r059.csv'):
        for r in csv.DictReader(open(ROOT + '/tables/' + f, encoding='utf-8', errors='replace')):
            lab.setdefault(r['name'].strip().lower(), r['value'].strip())
    blobs = {}
    live = sorted(glob.glob(X + '/from_lab/*.csv') + glob.glob(X + '/from_lab/*.md'))   # the lab's drop as it is now: our tables/ copies can be older
    for f in sorted(glob.glob(ROOT + '/tables/from_lab_*.csv')) + [ROOT + '/docs/EXCHANGE_REQUESTS.md'] + live:
        if 'var_defaults' not in f: blobs[('exchange:' if f in live else '') + os.path.basename(f)] = open(f, encoding='utf-8', errors='replace').read().lower()
    if not live: print('NOTE: %s/from_lab not readable: only our imported copies of the lab tables were searched' % X)
    return scr, lab, blobs

def tribes_names():
    """every `$name` written anywhere in the Tribes tree (source and scripts): name -> number of files. Tribes first (owner,
    2026-11-23): a variable Tribes also has is explained by its source, a game run adds little."""
    n = collections.Counter(); pat = re.compile(NAME.decode()); files = 0
    for dp, dn, fn in os.walk(ROOT + '/tribes'):
        dn[:] = [x for x in dn if x != '.git']
        for f in fn:
            if not f.lower().endswith(('.cpp', '.h', '.cs', '.c', '.inl', '.gui')): continue
            try: t = open(os.path.join(dp, f), encoding='latin-1').read()
            except OSError: continue
            files += 1
            for v in set(m.group(0).lower() for m in pat.finditer(t)): n[v] += 1
    return n, files

def score(rows):
    """recon calls in swapped files against the table"""
    swapped = {}
    for line in open(ROOT + '/tools/swaps.txt'):
        p = line.split()
        if len(p) >= 2 and p[0].startswith('recon/') and not line.startswith('#'): swapped[p[0]] = int(p[1], 16)
    pat = re.compile(r'(get|set|add|remove)(Bool|Int|Float)?Variable\s*\(\s*(?:[^",()]*,\s*)?"(\$[A-Za-z_][A-Za-z0-9_:]*)"')
    truth = collections.defaultdict(set)
    for path in swapped:
        try: text = open(ROOT + '/' + path, encoding='latin-1').read()
        except OSError: continue
        text = re.sub(r'//[^\n]*', '', text)
        text = re.sub(r'(?ms)^#if(?:def DEBUG| 0)\b.*?^#(?:endif|else)', '', text)   # not compiled into retail (soundFXPlugin's $SFXMetrics)
        for m in pat.finditer(text): truth[(m.group(3).lower(), m.group(1) + (m.group(2) or ''))].add(path)
    have = collections.defaultdict(set)
    for row in rows.values():
        for kind, f, fn, u in row['refs']: have[row['name'].lower()].add(kind)
    ok = [k for k in truth if k[1] in have.get(k[0], ())]
    miss = sorted(k for k in truth if k not in ok)
    print('gate: %d of %d (name, access) pairs of the swapped recon files are in the table with that access' % (len(ok), len(truth)))
    for name, kind in miss[:40]:
        print('  MISS %-40s %-9s table has: %-40s %s' % (name, kind, ','.join(sorted(have.get(name, ()))) or '(no row or no reference)', sorted(truth[(name, kind)])[0]))
    if len(miss) > 40: print('  ... and %d more misses' % (len(miss) - 40))
    return len(ok), len(truth)

def main():
    d = open(EXE, 'rb').read()
    rows, tails = build(d)
    if '--score' in argv: score(rows); return
    scr, lab, blobs = crosses(); trib, tfiles = tribes_names()
    state = {int(r['addr'], 16): r['status'] for r in csv.DictReader(open(ROOT + '/tables/match_status.csv'))}
    out = []; nref = 0; kinds_all = collections.Counter(); noise = []
    for name in sorted(rows, key=str.lower):
        row = rows[name]; low = name.lower()
        kinds = collections.Counter(k if not k.startswith(('data:', 'code:')) else k.split(':')[0] for k, f, fn, u in row['refs'])
        fl = []
        for k, f, fn, u in row['refs']:
            s = '%#x %s' % (f, fn or '?') if f else k
            if s not in fl: fl.append(s)
        us = []
        for k, f, fn, u in row['refs']:
            if u and u not in us: us.append(u)
        named = [b for b, t in blobs.items() if low in t]
        if not row['refs'] and '::' not in name and len(name) <= 4: noise.append(name); continue    # bytes that read like a name
        ks = {k for k, f, fn, u in row['refs']}
        reads = any(k.startswith('get') or k == 'add' for k in ks); sets = any(k.startswith('set') for k in ks)
        role = ('switch' if reads and not sets else 'output' if sets and not reads else 'internal' if reads and sets else
                'unresolved' if row['refs'] else 'no reference')
        if role in ('switch', 'output') and any(k.startswith(('call:', 'data:')) for k in ks): role += '?'   # an access we could not name may be the other kind
        stem = re.sub(r'(\d+|SortInc|Sort)$', '', name)
        if role.startswith('switch') and stem != name and stem in rows: role = 'family'      # $client::GFLServerList3: the exe builds the name from
                                                                                              # the stem row to set it (saved list columns), reads it whole
        s = scr.get(low)
        known = bool(s) or low in lab or bool(named)
        nref += bool(row['refs'])
        for k in kinds: kinds_all[k.split(':')[0]] += 1
        out.append(dict(name=name, string_addr=' '.join('%#x' % a for a in row['addrs']), refs=len(row['refs']),
                        access='; '.join('%s x%d' % (k, n) if n > 1 else k for k, n in sorted(kinds.items())),
                        role=role, functions='; '.join(fl), units='; '.join(us),
                        code_state=' '.join('%s:%d' % kv for kv in sorted(collections.Counter(state.get(f, '?') for f in {f for k, f, fn, u in row['refs'] if f}).items())),
                        tribes_files=trib.get(low, 0) or '',
                        in_scripts=' '.join('%s:%d' % kv for kv in sorted(s.items())) if s else '',
                        lab_default=lab.get(low, ''), named_in='; '.join(named), unknown_to_scripts_and_lab='' if known else 'yes'))
    with open(OUT, 'w', newline='') as fh:
        w = csv.DictWriter(fh, fieldnames=list(out[0])); w.writeheader(); w.writerows(out)
    unk = [r for r in out if r['unknown_to_scripts_and_lab']]
    print('%d variable names as whole strings in %s; %d with a reference found, %d with none' % (len(out), os.path.basename(EXE), nref, len(out) - nref))
    print('rows by access (a name can have several): ' + ', '.join('%s %d' % kv for kv in kinds_all.most_common()))
    print('in the script corpus: %d; in the lab start-up sweep: %d; named in another lab table or a request: %d' % (
        sum(1 for r in out if r['in_scripts']), sum(1 for r in out if r['lab_default']), sum(1 for r in out if r['named_in'])))
    print('in no script, no lab table and no request: %d (of them with a reference: %d)' % (len(unk), sum(1 for r in unk if r['refs'])))
    print('  by namespace: ' + ', '.join('%s %d' % kv for kv in collections.Counter(r['name'].split('::')[0] if '::' in r['name'] else '(none)' for r in unk).most_common(12)))
    print('  by role: ' + ', '.join('%s %d' % kv for kv in collections.Counter(r['role'] for r in unk).most_common()))
    cand = [r for r in unk if r['role'].startswith('switch') and not r['tribes_files']]
    print('  of the %d switch rows: %d are also named in the Tribes tree (%d files read; its source explains them); of the other %d, %d are read by code not yet reconstructed (code_state has unstarted): %s' % (
        sum(1 for r in unk if r['role'].startswith('switch')), sum(1 for r in unk if r['role'].startswith('switch') and r['tribes_files']), tfiles, len(cand),
        sum(1 for r in cand if 'unstarted' in r['code_state']), ' '.join(r['name'] for r in cand if 'unstarted' in r['code_state'])))
    if not tfiles: print('NOTE: no Tribes tree under tribes/: column tribes_files is empty, not zero')
    print('left out: %d strings of at most 3 letters with no `::` and no reference (data that reads like a name): %s' % (len(noise), ' '.join(noise)))
    print('left out: %d names seen only as the tail of a longer string (%d places), e.g. %s' % (len([t for t in tails if t not in rows]), sum(n for t, n in tails.items() if t not in rows), ', '.join(sorted(t for t in tails if t not in rows)[:5])))
    print('wrote ' + os.path.relpath(OUT, ROOT))
    if '--list' in argv:
        for r in unk: print('  %-38s %-10s %-26s %s' % (r['name'], r['role'], r['access'][:26], r['functions'][:90]))
    if '--range' in argv:                             # the rows of one class run or file: what a lab run could decide for it
        lo, hi = (int(v, 16) for v in argv[argv.index('--range') + 1].split(':')); n = 0
        for r in out:
            fs = [f for f in r['functions'].split('; ') if f.startswith('0x') and lo <= int(f.split()[0], 16) < hi]
            if fs:
                n += 1; print('  %-34s %-10s %-22s %-9s %s' % (r['name'], r['role'], r['access'][:22], 'UNKNOWN' if r['unknown_to_scripts_and_lab'] else 'known', '; '.join(fs)[:80]))
        print('%d variable names referenced in %#x-%#x (UNKNOWN = in no script, no lab table, no request)' % (n, lo, hi))

main()

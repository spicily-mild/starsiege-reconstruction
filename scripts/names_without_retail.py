#!/usr/bin/env python3
"""Lists function names the project knows only at another build's (1.004) address, with a proposed retail 1.000 address where the tables allow. Standard library only.

usage (repo root): python3 -I scripts/names_without_retail.py [--all] [--line] [--gate]
  default  one table (40 lines; --all for every row): source table, 1.004 address, name, confidence, proposed retail
           address, how, verdict. Proposals first.
  --line   one summary line for session_start.py (counts by source table, how many have a proposal, what is left out)
  --gate   re-run the measurement below
It NEVER writes a table. Filling the addresses in is a separate step, by the owner's session. Names are guesses; so are proposals.

Method (evidence already in the tables, nothing disassembled): tables/function_names_retail.csv pairs retail addresses with
1.004 addresses (column addr_1004, 7117 pairs). Inside one stretch of code the two builds differ by a constant. For a name at 1.004
address X the tool takes the nearest pair below and the nearest pair above (by 1.004 address), delta = addr_1004 - retail, and
proposes X - delta. The target must be a retail function start (every row of function_names_retail.csv is one) and must lie between
the neighbours' retail addresses and not already be paired with another 1.004 address. Verdicts:
  paired        X itself is paired in function_names_retail.csv but the name is not on that retail function (listed since 2026-11-26)
  agree         both neighbours give the same delta, target is a free retail function start
  one-neighbour the neighbours' deltas differ (or only one side exists); the nearer neighbour's delta is used
  no-proposal   target is not a retail function start, or is out of order, or taken by another pair
A name is counted as filled (not listed) when its row already has a retail address, when the same name stands as best_name anywhere in
function_names_retail.csv, or when the proposed retail function carries it already (with or without its namespace). When the proposed
function carries ANOTHER name the row says so ("retail function HAS the name X"): the proposal or one of the two names is wrong.
Sources in scope: code_analysis_names_retail (addr_retail empty), definition_ctors_retail, script_callbacks_retail (addr_retail
empty), ctor_dtor_renames (addr_1004 only).
What this tool leaves out (printed too): tables of the June 1999 MSVC debug build (decorated names, no address of our exe);
missing_functions_retail (addresses without names); strings_new_in_1004 (functions new in 1.004: probably absent from 1.000);
memstar_function_pairs (pointer names, not function names); names with no address in any table; names whose 1.004 address is in
no table at all. Sizes are not compared: no table holds the 1.004 sizes.

GATE (2026-11-26, leave-one-out: the pair under test is removed from the neighbour list; truth = every pair of
function_names_retail.csv, then the 169 code_analysis rows whose filled addr_retail agrees with the pair table, scored with the
code_analysis addr_retail itself). Figures are printed by --gate; recorded in docs/HARNESS.md. If `agree` is under 95% right the
tool labels its proposals "HINT" in the output.
"""
import sys, os, csv, bisect, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
T = lambda f: ROOT + '/tables/' + f
rd = lambda f: list(csv.DictReader(open(T(f), encoding='utf-8', errors='replace', newline='')))
H = lambda s: int(s, 16)
fn = rd('function_names_retail.csv')
starts = {H(r['addr']) for r in fn}
best = {r['best_name'] for r in fn if r['best_name']}
name_at = {H(r['addr']): r['best_name'] for r in fn if r['best_name']}      # what a proposed retail function is called already (lead, 2026-11-26)
pairs = {}                       # 1004 -> retail
for r in fn:
    if r['addr_1004']:
        try: pairs[H(r['addr_1004'])] = H(r['addr'])
        except ValueError: pass

def propose(x, pairs, keys=None, hide=None):
    """returns (retail or None, how, verdict)"""
    keys = keys or sorted(pairs)
    if x in pairs and x != hide:
        return pairs[x], 'paired in function_names_retail', 'pair'
    i = bisect.bisect_left(keys, x)
    lo = hi = None
    j = i - 1
    while j >= 0 and keys[j] == hide: j -= 1
    if j >= 0: lo = keys[j]
    j = i
    while j < len(keys) and (keys[j] == hide or keys[j] == x): j += 1
    if j < len(keys): hi = keys[j]
    cand = []
    for a in (lo, hi):
        if a is not None: cand.append((abs(x - a), a - pairs[a], a))
    if not cand: return None, 'no neighbour', 'no-proposal'
    taken = {v for k, v in pairs.items() if k != hide}
    ds = {c[1] for c in cand}
    how = ''.join('' for _ in ())
    cand.sort()
    d = cand[0][1]
    r = x - d
    how = 'delta %s from %s' % (hex(d) if d >= 0 else '-' + hex(-d), ' & '.join('%#x' % c[2] for c in cand))
    if r not in starts: return None, how + '; target not a function start', 'no-proposal'
    if r in taken: return None, how + '; target paired to another', 'no-proposal'
    if lo is not None and hi is not None and not (pairs[lo] < r < pairs[hi]):
        return None, how + '; out of order', 'no-proposal'
    return r, how, ('agree' if len(cand) == 2 and len(ds) == 1 else 'one-neighbour')

def rows():
    out = []
    for r in rd('code_analysis_names_retail.csv'):
        if not r['addr_retail']: out.append(('code_analysis', r['addr'], r['name'], r['confidence']))
    for r in rd('definition_ctors_retail.csv'):
        if not r['addr_retail']: out.append(('definition_ctors', r['addr'], r['name'], ''))
    for r in rd('script_callbacks_retail.csv'):
        if not r['addr_retail']: out.append(('script_callbacks', r['addr'], r['proposed_name'], ''))
    for r in rd('ctor_dtor_renames.csv'):
        out.append(('ctor_dtor_renames', r['addr_1004'], r['new_name'], ''))
    return out

LEFT = ('left out: June 1999 MSVC debug-build tables (no address of our exe); missing_functions_retail (no names); '
        'strings_new_in_1004 (new in 1.004); memstar_function_pairs (pointer names); no sizes compared')

QUALIFIED = []                   # rows dropped because the proposed retail function carries the same name (printed as a count)
def listing():
    keys = sorted(pairs); res = []
    for src, a, name, conf in rows():
        try: x = H(a)
        except ValueError: continue
        if name in best: continue
        if x in pairs:              # the pair table knows the retail function, but the name is not on it (lead, 2026-11-26: these were skipped)
            r, how, v = pairs[x], 'pair table (carry_names_retail.py)', 'paired'
        else:
            r, how, v = propose(x, pairs, keys)
        have = name_at.get(r) if r is not None else None
        if have and (have == name or have.endswith('::' + name) or name.endswith('::' + have)):       # on the function already, with or without its
            QUALIFIED.append((name, have)); continue                                                  # namespace (Net::PacketStream::processRecorder): filled
        if have: how += '; retail function HAS the name ' + have
        res.append((src, a, name, conf, r, how, v))
    return res

def gate():
    keys = sorted(pairs)
    def run(items, label, truth):
        c = collections.Counter(); ok = collections.Counter()
        for x in items:
            r, how, v = propose(x, pairs, keys, hide=x)
            c[v] += 1
            if r is not None and r == truth(x): ok[v] += 1
        n = len(items)
        print('%s: %d truth rows; no-proposal %d' % (label, n, c['no-proposal']))
        for v in ('agree', 'one-neighbour'):
            print('  %-13s %5d proposals, %5d right (%.1f%%)' % (v, c[v], ok[v], 100.0 * ok[v] / c[v] if c[v] else 0))
        return ok['agree'] / c['agree'] if c['agree'] else 0
    f = run(keys, 'all pairs of function_names_retail', lambda x: pairs[x])
    ca = {H(r['addr']): H(r['addr_retail']) for r in rd('code_analysis_names_retail.csv') if r['addr_retail']}
    ca = {k: v for k, v in ca.items() if pairs.get(k) == v}
    run(sorted(ca), 'code_analysis rows with addr_retail', lambda x: ca[x])
    return f

def main():
    a = sys.argv[1:]
    if '--gate' in a: gate(); return
    res = listing()
    byc = collections.Counter(r[0] for r in res)
    withp = collections.Counter(r[0] for r in res if r[4] is not None)
    if '--line' in a:
        print('%d names known only at a 1.004 address (%s); retail address: %d from the pair table, %d proposed (%d agree), %d none; %d of the targets have '
              'another name; left out: the June 1999 debug-build names and 3 tables without usable names (the tool prints them)'
              % (len(res), ', '.join('%s %d' % (k, v) for k, v in byc.items()), sum(1 for r in res if r[6] == 'paired'),
                 sum(1 for r in res if r[6] in ('agree', 'one-neighbour')), sum(1 for r in res if r[6] == 'agree'),
                 sum(1 for r in res if r[4] is None), sum(1 for r in res if 'HAS the name' in r[5]))); return
    order = {'paired': -1, 'agree': 0, 'one-neighbour': 1, 'no-proposal': 2}
    res.sort(key=lambda r: (order[r[6]], r[0], r[1]))
    lim = len(res) if '--all' in a else 38
    print('%-17s %-9s %-34s %4s %-9s %-13s %s' % ('source', '1.004', 'name', 'conf', 'retail?', 'verdict', 'how (HINT: proposals are guesses)'))
    for r in res[:lim]:
        print('%-17s %-9s %-34s %4s %-9s %-13s %s' % (r[0], r[1], r[2][:34], r[3], '%#x' % r[4] if r[4] else '-', r[6], r[5]))
    if lim < len(res): print('... %d more (--all)' % (len(res) - lim))
    print('total %d; by source %s; with proposal %s; not listed: %d whose proposed retail function has the same name already (with or without its namespace)' % (len(res), dict(byc), dict(withp), len(QUALIFIED)))
    print(LEFT)
if __name__ == '__main__': main()

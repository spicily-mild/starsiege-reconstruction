#!/usr/bin/env python3
"""Gate of the five lever passes of cpp_permuter_next.py (2026-12-06): planted reversions, as GATE 2 of the permuter did.
usage (repo root): SS_WORK=work/t192/levers .venv/bin/python -I scripts/probes/permuter_levers_gate.py [--with-old]
For each lever one function that is EXACT today in a swapped recon file (the plants and the cases: scripts/probes/lever_sweep.py CASES):
the gate undoes the lever's winning form in a scratch copy (a text substitution, never in recon/), runs NEW on it (--depth 1, --max 60,
--out under the scratch folder) and prints one line: recovered by PASS / not recovered (best score) / no plant found.
Lever (e) has no exact function whose source shows a bare-mention form (the winning `this; this;` of SaveGame::loadSlotFile, report
c25_slot, is in no source), so its case is the open function itself (not exact before: 88.5 % raw): the permuter must reach exact on it.
Then the old gates' cases that re-run cheaply: GATE (Tank::tick, the nested `if` joined with `&&`: split_and/join_if) and GATE 2
(StaticShape::packUpdate, the bool local inlined: name_cond), on NEW. --with-old also runs OLD on the five (contrast; slow).
Passes when at least 4 of the 5 levers are recovered (by the lever's own pass) and both old cases are recovered. The last line is
`GATE PASSED` or `GATE FAILED (n)`; the line before it counts what was left out (candidates by reason, as the permuter reports them).
OLD and NEW below: the permuter before and after; the lead points them at the adopted tool later."""
import os, re, sys, subprocess
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
OLD = ROOT + '/scripts/cpp_permuter.py'
NEW = ROOT + '/scripts/cpp_permuter_next.py'
import lever_sweep as L
SCR = os.path.join(ROOT, os.environ.get('SS_WORK', 'work/t192/levers'))
LEVER_PASSES = {'a': ('name_call',), 'b': ('name_recv',), 'c': ('member_local',), 'd': ('scratch_width',), 'e': ('mention_add',)}
left = {'bcc32 timeout': 0, 'compile error': 0, 'no symbol': 0, 'no start line': 0}

def run(tool, path, func, sym, addr, out, mx):
    r = subprocess.run([ROOT + '/.venv/bin/python', '-I', tool, path, func, sym, addr, '--depth', '1', '--max', str(mx), '--out', out],
                       capture_output=True, text=True, env=dict(os.environ, SS_WORK=os.environ.get('SS_WORK', 'work/t192/levers')))
    t = r.stdout; st = re.search(r'^start .*?exact (\w+).*?raw ([\d.]+)%', t, re.M)
    if not st: left['no start line'] += 1
    for k in ('bcc32 timeout', 'compile error', 'no symbol'):
        m = re.search(r'candidates left out:.*?%s (\d+)' % k, t)
        if m: left[k] += int(m.group(1))
    ex = re.search(r'^EXACT after (\S+)', t, re.M); best = re.search(r'^best: .*?-S ([\d.]+) raw ([\d.]+)', t, re.M)
    return (st.group(1) == 'True') if st else None, (ex.group(1).split('+') if ex else None), (best.groups() if best else None), (t + r.stderr)[-300:]
def verdict(key, ex, best, tail, start_exact):
    if start_exact is None: return False, 'unchanged start line missing: ' + tail.replace('\n', ' ')[-160:]
    if start_exact: return False, 'no plant found (the planted file is still exact)'
    if ex: return True, 'recovered by %s' % '+'.join(ex)
    return False, 'not recovered (best -S %s raw %s)' % (best or ('?', '?'))

def main():
    with_old = '--with-old' in sys.argv; old_fail = 0; got = 0
    for key in sorted(list(L.CASES) + list(L.CASES_OPEN)):
        case = L.CASES.get(key) or L.CASES_OPEN[key]
        if key in L.CASES:
            pl = L.plant(case, key)
            if not pl: print('(%s) %-52s no plant found (plant text not found in %s)' % (key, case['what'], case['file'])); continue
            path = pl[0]
        else: path = os.path.join(ROOT, case['file'])
        tools = (('NEW', NEW), ('OLD', OLD)) if with_old else (('NEW', NEW),)
        for tag, tool in tools:
            se, ex, best, tail = run(tool, path, case['func'], case['sym'], case['addr'], os.path.join(SCR, 'out_%s_%s' % (tag, key)), 60)
            ok, msg = verdict(key, ex, best, tail, se)
            own = ex is not None and any(p in LEVER_PASSES[key] for p in ex)
            if tag == 'NEW':
                if ok and not own: msg += ' (not the lever pass: %s)' % '/'.join(LEVER_PASSES[key]); ok = False
                got += ok
            print('(%s) %-52s %s: %s' % (key, case['what'], tag, msg), flush=True)
    # the old gates' cases, on NEW
    s = open(ROOT + '/recon/program/code/tank_p1a.cpp', encoding='latin-1').read()
    was = "         if (isFlagged())\n            if (!flags5d8.test(0x10) && !flag2fd)\n            sub_430f70();"
    old_cases = [('GATE   Tank::tick (split_and/join_if)', 'recon/program/code/tank_p1a.cpp', 'Tank::tick(', '@Tank@tick$', '0x42ef94',
                  [(was, "         if (isFlagged() && !flags5d8.test(0x10) && !flag2fd)\n            sub_430f70();")], ('join_if', 'split_and')),
                 ('GATE 2 StaticShape::packUpdate (name_cond)', 'recon/program/code/staticShape_p3a.cpp', 'StaticShape::packUpdate(', '@StaticShape@packUpdate$', '0x454b74',
                  [("   bool animFlag = (mask & 0x10) != 0;\n", ""), ("writeFlag(animFlag)", "writeFlag((mask & 0x10) != 0)")], ('name_cond',))]
    for name, f, func, sym, addr, edits, passes in old_cases:
        t = open(os.path.join(ROOT, f), encoding='latin-1').read(); bad = False
        for a, b in edits:
            if t.count(a) != 1: bad = True
            t = t.replace(a, b)
        if bad: print('%-44s no plant found' % name); old_fail += 1; continue
        lib = os.path.basename(os.path.dirname(os.path.dirname(f))); d = os.path.join(SCR, 'plant', 'old', lib, 'code'); os.makedirs(d, exist_ok=True)
        p = os.path.join(d, os.path.basename(f)); open(p, 'w', encoding='latin-1').write(t)
        se, ex, best, tail = run(NEW, p, func, sym, addr, os.path.join(SCR, 'out_old_' + sym.strip('@$').replace('@', '_')), 120)
        ok, msg = verdict(None, ex, best, tail, se)
        if ok and not any(x in passes for x in ex): msg += ' (expected %s)' % '/'.join(passes)
        old_fail += not ok; print('%-44s NEW: %s' % (name, msg), flush=True)
    print('levers recovered by their own pass: %d of 5 (needs 4)' % got)
    print('left out: candidates %s' % ', '.join('%s %d' % kv for kv in left.items()))
    n = (0 if got >= 4 else 1) + old_fail          # lever misses count only through the 4-of-5 rule; both old cases must recover
    print('GATE PASSED' if n == 0 else 'GATE FAILED (%d)' % n)
    return n
if __name__ == '__main__': sys.exit(1 if main() else 0)

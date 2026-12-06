#!/usr/bin/env python3
"""Planted-edit probe: how many WRONG edits do the checks a function passes on its way to "exact" flag? (2026-12-06, outside review's doubt:
"a per-function compare normalises call and data targets, so a wrong callee, global, delete or cast can read as exact")

One command (repo root, ~3-6 min; scratch only, nothing under recon/ tables/ tools/ is written):
  .venv/bin/python -I scripts/probes/planted_edits.py [PLANT_ID ...]        (no id: all 25 plants + the 4 controls)
Method: each plant is ONE edit (a text replacement) in a scratch copy of a recon file whose functions are exact today and which is swapped
(tools/swaps.txt); the copy lives in SCRATCH/p/<id>/<lib>/code/ (same lib folder name, so includes resolve). Gate before it counts: it must
compile, and for the 20 wrong plants the object must differ from the unplanted object (OBJ-bytes; the kind of difference is printed:
code / data / fixup-only). Checks run per plant:
  tf  scripts/try_func.py strict         flagged = verdict is not SAME-SHAPE
  fd  scripts/funcdiff.py strict         flagged = no line "identical after normalisation"
  ts  scripts/target_sweep.py --file     flagged = a WRONG/INCONSISTENT row for the function (UNKNOWN is printed as ts? : counts as a miss)
  pf  scripts/swap_preflight.py          flagged = PREFLIGHT FAIL (reasons printed; SS_SWAPS copy with the file's line pointing at the copy,
                                         SS_WORK = SCRATCH with a copy of the last relink's objects and prep.log)
Controls: 4 edits that change no byte (a local renamed, parentheses): none may be flagged; 1 positive control (a changed constant in code:
tf, fd, pf must flag it); the unplanted file of each plant must read clean on tf, fd, ts, pf. The result line says confirmed|refuted|partly|undecided.
Leaves out: plants are single-line edits in 6 files; the relink (the real arbiter) is not run; the checks run on functions already exact.
Prints: one table, the per-check rates by kind, and a last line RESULT: ... ; every dropped plant is counted in the line before it.
"""
import os, re, shutil, subprocess, sys, concurrent.futures as cf
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(ROOT); sys.path.insert(0, ROOT + '/scripts')
import calibrate as c
PY = ROOT + '/.venv/bin/python'
S = 'work/t192/gate_positives'            # scratch (git-ignored)
SWAPS = open('tools/swaps.txt').read().splitlines()

def P(i, kind, rel, sym, addr, edits): return dict(id=i, kind=kind, rel=rel, sym=sym, addr=addr, edits=edits)
M = 'recon/common/code/simMarker.cpp'; G = 'recon/common/code/simShapeGroupRep.cpp'; T = 'recon/console/code/tagDictionary.cpp'
ST = 'recon/core/code/stringTable.cpp'; CO = 'recon/console/code/console.cpp'; TS = 'recon/common/code/simTSShape.cpp'
PLANTS = [
 P('C1', 'callee', M, 'SimMarker@onSimEditEvent', '0x673cc8', [('ghostsOn();', 'ghostsOff();', 0)]),
 P('C2', 'callee', M, 'SimMarker@onAdd', '0x673bd0', [('shapeOff();    // server', 'shapeOn();    // server', 0)]),
 P('C3', 'callee', G, 'SimShapeGroupRep@addToTimerSet', '0x675e20', [('pSimTimerSet->addObject(this);', 'pSimTimerSet->removeObject(this);', 0)]),
 P('C4', 'callee', T, 'TagDictionary@addEntry', '0x5ce4a8', [('if(idToDefine(value))', 'if(idToString(value))', 0)]),
 P('C5', 'callee', CO, 'CMDConsole@setVariable', '0x5d43f0', [('stringTable.insert(name)', 'stringTable.lookup(name)', 0)]),
 P('C6', 'callee', CO, 'CMDConsole@getVariable', '0x5d44d8', [('stringTable.insert(name)', 'stringTable.lookup(name)', 1)]),
 P('C7', 'callee', M, 'SimMarker@onRemove', '0x673c8c', [('shapeOff();\n   Parent::onRemove();', 'shapeOn();\n   Parent::onRemove();', 0)]),
 P('D1', 'data', CO, 'CMDConsole@printf', '0x5d42bc', [('if(!printLevel)\n      return;\n\n   va_list argptr;\n   va_start(argptr, fmt);\n   dbprint(1', 'if(!consoleLogMode)\n      return;\n\n   va_list argptr;\n   va_start(argptr, fmt);\n   dbprint(1', 0)]),
 P('D2', 'data', CO, 'CMDConsole@dbprint$', '0x5d4308', [('if(logBufferEnabled)', 'if(CMDConsole::updateMetrics)', 0)]),
 P('D3', 'data', CO, 'CMDConsole@$bctr', '0x5d3f38', [('CMDConsole::Int, &CMDConsole::printLevel)', 'CMDConsole::Int, &consoleLogMode)', 0)]),
 P('D4', 'data(literal)', T, 'TagDictionary@addEntry', '0x5ce4a8', [('defined to a tag.', 'defined to a tab.', 0)]),
 P('D5', 'data(func ptr)', CO, 'CMDConsole@$bctr', '0x5d3f38', [('"exec",   c_exec);', '"exec",   c_eval);', 0)]),
 P('D6', 'data', T, 'TagDictionary@writeHeader', '0x5ce614', [('sizeof(TAG_ASCII_HEADER)-1, TAG_ASCII_HEADER)', 'sizeof(TAG_ASCII_HEADER)-1, TAG_ASCII_ID)', 0)]),
 P('T1', 'delete[]', ST, 'DataBlock@$bdtr', '0x55d894', [('delete[] data;', 'delete data;', 0)]),
 P('T2', 'delete[]', TS, 'SimTSShape@$bdtr', '0x67e9d8', [('delete [] m_pShapeName;', 'delete m_pShapeName;', 0)]),
 P('T3', 'cast', G, 'SimShapeGroupRep@removeFromTimerSet', '0x675e70', [('dynamic_cast<SimSet*>', 'dynamic_cast<SimGroup*>', 1)]),
 P('T4', 'cast', G, 'SimShapeGroupRep@addToTimerSet', '0x675e20', [('dynamic_cast<SimSet*>', 'dynamic_cast<SimGroup*>', 0)]),
 P('K1', 'addend', CO, 'CMDConsole@$bctr', '0x5d3f38', [('&CMDConsole::printLevel);', '&CMDConsole::printLevel + 1);', 0)]),
 P('K2', 'addend', CO, 'CMDConsole@$bctr', '0x5d3f38', [('&logBufferEnabled);', '&logBufferEnabled + 1);', 0)]),
 P('K3', 'addend', T, 'TagDictionary@writeHeader', '0x5ce614', [('sizeof(TAG_ASCII_HEADER)-1, TAG_ASCII_HEADER)', 'sizeof(TAG_ASCII_HEADER)-1, TAG_ASCII_HEADER + 1)', 0)]),
 P('N1', 'control', ST, 'DataChunker@alloc', '0x55d820', [('(size + 3) & ~3', '((size + 3) & ~3)', 0)]),
 P('N2', 'control', T, 'TagDictionary@addEntry', '0x5ce4a8', [('tempTag', 'tmpTag', 'all')]),
 P('N3', 'control', CO, 'CMDConsole@log$', '0x5d41b8', [('if(!consoleLogMode)', 'if(!(consoleLogMode))', 0)]),
 P('N4', 'control', G, 'SimShapeGroupRep@addToTimerSet', '0x675e20', [('if (m_isInTimerSet == true)', 'if ((m_isInTimerSet == true))', 0)]),
 P('P0', 'positive', ST, 'DataChunker@alloc', '0x55d820', [('(size + 3) & ~3', '(size + 7) & ~3', 0)]),
]

def run(cmd, env=None, cwd=None):
    e = dict(os.environ); e.update(env or {})
    p = subprocess.run(cmd, capture_output=True, text=True, env=e, timeout=600)
    return p.returncode, p.stdout + p.stderr

def swapfields(rel):
    for l in SWAPS:
        t = l.split('#')[0].split()
        if t and t[0] == rel: return t[1:]
    return None

def make_copy(base, rel, edits):
    """-> (path relative to the repo, error or None)"""
    lib = rel.split('/')[1]; dst = '%s/%s/%s/code/%s' % (S, base, lib, os.path.basename(rel))
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    txt = open(rel, newline='').read()
    for old, new, occ in edits:
        old, new = old.replace('\n', '\r\n') if '\r\n' in txt else old, new.replace('\n', '\r\n') if '\r\n' in txt else new
        n = txt.count(old)
        if n == 0 or (occ != 'all' and occ >= n): return dst, 'edit text not found (%d hits, occurrence %s)' % (n, occ)
        if occ == 'all': txt = txt.replace(old, new)
        else:
            i = -1
            for _ in range(occ + 1): i = txt.index(old, i + 1)
            txt = txt[:i] + new + txt[i + len(old):]
    open(dst, 'w', newline='').write(txt); return dst, None

def checks(tag, src, rel, sym, addr):
    """the four checks on one source (a path relative to the repo) -> dict; files go to SCRATCH/<tag>/"""
    r = {}; wd = '%s/%s' % (S, tag); os.makedirs(wd, exist_ok=True)
    rc, o = run([PY, '-I', 'scripts/try_func.py', os.path.abspath(src), sym, addr], {'SS_WORK': wd})
    r['tf'] = o.split()[0] if o.split() else '?'
    obj = '%s/tf/%s.obj' % (wd, os.path.basename(src)[:-4]); r['obj'] = obj if os.path.exists(obj) else None
    if r['obj']:
        rc, o = run([PY, '-I', 'scripts/funcdiff.py', r['obj'], sym, addr])
        r['fd'] = 'ok' if re.search(r'^identical after normalisation', o, re.M) else 'FLAG'
        r['fd_note'] = ([l for l in o.splitlines() if l.startswith('same instructions') or 'XT' in l or 'similarity' in l] or [''])[0][:70]
    else: r['fd'] = '-'; r['fd_note'] = 'no object'
    rc, o = run([PY, '-I', 'scripts/target_sweep.py', '--file', os.path.abspath(src), '--work', wd + '/ts', '--out', wd + '/ts.csv'])
    hits = [l for l in o.splitlines() if re.match(r'(WRONG|INCONSISTENT) ', l) and sym.split('@')[-1].rstrip('$') in l]
    allw = [l for l in o.splitlines() if re.match(r'(WRONG|INCONSISTENT) ', l)]
    m = re.search(r'fixups (\d+): ok (\d+).*?unknown (\d+) ', o)
    r['ts'] = 'FLAG' if hits else ('flag-other' if allw else ('ts?unknown' if m and int(m.group(3)) else ('ok' if m else 'no-run')))
    r['ts_note'] = (hits or allw or [(m.group(0)[:50] if m else o.strip()[-80:])])[0][:110]
    f = swapfields(rel); line = ' '.join([src] + f)
    sw = '%s/swaps.txt' % wd; open(sw, 'w').write('\n'.join(l if (l.split('#')[0].split() or [''])[0] != rel else line for l in SWAPS) + '\n')
    os.makedirs(wd + '/pf', exist_ok=True)
    rc, o = run([PY, '-I', 'scripts/swap_preflight.py', src] + f, {'SS_SWAPS': sw, 'SS_WORK': S, 'SS_PF_OUT': wd + '/pf'})
    r['pf'] = 'FLAG' if o.startswith('PREFLIGHT FAIL') else ('ok' if o.startswith('PREFLIGHT PASS') else 'no-run')
    r['pf_note'] = '; '.join(re.sub(r'^\s*reason:\s*', '', l)[:60] for l in o.splitlines() if l.strip().startswith('reason:'))[:130] or o.splitlines()[0][:60]
    m = re.search(r'^1 strict\s+(\d+) of (\d+)', o, re.M); r['pf_strict'] = 'FLAG' if m and m.group(1) != m.group(2) else 'ok'
    r['pf_ext'] = 'FLAG' if re.search(r'reason:\s*(extern|unresolved|bound|external)', o, re.I) else 'ok'
    return r

def do(p):
    src, err = make_copy('p/' + p['id'], p['rel'], p['edits'])
    if err: return dict(p, err=err)
    r = checks('p/' + p['id'], src, p['rel'], p['sym'], p['addr']); r.update(p); r['src'] = src; return r

def main():
    ids = sys.argv[1:]; plants = [p for p in PLANTS if not ids or p['id'] in ids]
    rels = sorted({p['rel'] for p in plants}); base = {}
    def b(rel):
        src, _ = make_copy('b/' + os.path.basename(rel)[:-4], rel, [])
        p0 = next(p for p in plants if p['rel'] == rel)
        return rel, checks('b/' + os.path.basename(rel)[:-4], src, rel, p0['sym'], p0['addr'])
    with cf.ThreadPoolExecutor(3) as ex:
        for rel, r in ex.map(b, rels): base[rel] = r
        res = list(ex.map(do, plants))
    dropped = {}
    print('%-3s %-14s %-24s %-9s %-4s %-4s %-5s %-5s %-7s %-7s' % ('id', 'kind', 'function', 'obj-diff', 'tf', 'fd', 'ts', 'pf', 'pf-str', 'pf-ext'))
    for r in res:
        if 'err' in r: dropped['plant edit failed: ' + r['err']] = dropped.get('plant edit failed: ' + r['err'], 0) + 1; print('%-3s %-14s DROPPED %s' % (r['id'], r['kind'], r['err'])); continue
        bo = base[r['rel']]['obj']
        if not r['obj']:
            dropped['plant did not compile'] = dropped.get('plant did not compile', 0) + 1; print('%-3s %-14s DROPPED: no compile' % (r['id'], r['kind'])); r['invalid'] = True; continue
        a = c.parse_omf(bo); z = c.parse_omf(r['obj']); same_file = open(bo, 'rb').read() == open(r['obj'], 'rb').read()
        text = [k for k in a[1] if a[1][k] != z[1].get(k)]
        r['diff'] = 'same' if same_file else ('code/data' if text else 'fixup-only')
        tk = lambda o: next((k for k, n in o[3].items() if 'TEXT' in n), None)
        ta, tz = a[1].get(tk(a), b''), z[1].get(tk(z), b''); mk = a[2].get(tk(a), set()) | z[2].get(tk(z), set())
        r['len'] = 'len=' if len(ta) == len(tz) else 'LEN!'
        r['dB'] = sum(1 for i in range(min(len(ta), len(tz))) if ta[i] != tz[i] and i not in mk)
        r['invalid'] = (r['diff'] == 'same') != (r['kind'] == 'control') or (r['kind'] not in ('control', 'positive') and r['len'] != 'len=')
        print('%-3s %-14s %-24s %-9s %-4s %-4s %-5s %-5s %-7s %-7s%s' % (r['id'], r['kind'], r['sym'][:24], r['diff'], r['tf'].replace('SAME-SHAPE', 'ok')[:4], r['fd'], r['ts'][:5], r['pf'], r['pf_strict'], r['pf_ext'], '  INVALID' if r['invalid'] else '') + '  text %s dB=%d' % (r['len'], r['dB']))
        print('      ts: %s | pf: %s | fd: %s' % (r['ts_note'][:80], r['pf_note'][:80], r['fd_note']))
    print('baselines (unplanted file, functions of the plants; every check must read clean):')
    bad = 0
    for rel, r in sorted(base.items()):
        ok = r['tf'] == 'SAME-SHAPE' and r['fd'] == 'ok' and r['ts'] in ('ok', 'ts?unknown') and r['pf'] == 'ok'; bad += (not ok)
        print('  %-44s tf %s fd %s ts %s pf %s%s' % (rel, r['tf'], r['fd'], r['ts'], r['pf'], '' if ok else '   NOT CLEAN: ' + r['pf_note'] + ' | ' + r['ts_note']))
    W = [r for r in res if r['kind'] not in ('control', 'positive') and 'err' not in r]; N = [r for r in res if r['kind'] == 'control' and 'err' not in r]
    Pz = [r for r in res if r['kind'] == 'positive' and 'err' not in r]
    flag = lambda r, k: r[k] == 'FLAG'
    tgt = lambda r: flag(r, 'ts') or flag(r, 'pf_ext')
    print('per check, wrong plants flagged (n=%d):' % len(W))
    kinds = sorted({r['kind'].split('(')[0] for r in W})
    for k in ('tf', 'fd', 'ts', 'pf', 'pf_strict', 'pf_ext'):
        print('  %-9s %2d of %d   ' % (k, sum(flag(r, k) for r in W), len(W)) + '  '.join('%s %d/%d' % (kd, sum(flag(r, k) for r in W if r['kind'].split('(')[0] == kd), sum(r['kind'].split('(')[0] == kd for r in W)) for kd in kinds))
    union = [r for r in W if any(flag(r, k) for k in ('tf', 'fd', 'ts', 'pf'))]
    missed_all = [r['id'] for r in W if r not in union]; ts_miss = [r['id'] for r in W if not flag(r, 'ts')]; pfx_miss = [r['id'] for r in W if not flag(r, 'pf_ext')]
    ctl_flag = [r['id'] for r in N if any(flag(r, k) for k in ('tf', 'fd', 'ts', 'pf'))]
    pos_ok = all(flag(r, 'fd') and flag(r, 'pf_strict') and r['tf'] != 'SAME-SHAPE' for r in Pz) and bool(Pz)
    invalid = [r['id'] for r in res if r.get('invalid')]
    print('union misses: %s | ts misses: %s | preflight extern misses: %s | controls flagged: %s | positive control caught: %s | invalid plants: %s | baselines not clean: %d'
          % (missed_all or 'none', ts_miss or 'none', pfx_miss or 'none', ctl_flag or 'none', pos_ok, invalid or 'none', bad))
    print('left out: %s; every plant above ran all four checks (not the relink)' % ('; '.join('%s x%d' % kv for kv in dropped.items()) or 'nothing dropped'))
    if not pos_ok or ctl_flag or bad or invalid or len(W) < 20: v = 'undecided'
    elif missed_all or len(ts_miss) > 2 or len(pfx_miss) > 2: v = 'confirmed'
    else: v = 'refuted'
    print('RESULT: %s (union flags %d of %d, ts flags %d of %d, preflight-extern flags %d of %d, controls flagged %d of %d, positive control %s)'
          % (v, len(union), len(W), len(W) - len(ts_miss), len(W), len(W) - len(pfx_miss), len(W), len(ctl_flag), len(N), 'caught' if pos_ok else 'NOT caught'))
main()

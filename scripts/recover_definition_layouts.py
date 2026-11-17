#!/usr/bin/env python3
"""Recover field layouts of the *Definition objects built by DatPlugin script commands.

usage: python3 -I recover_definition_layouts.py <outdir> <listing.asm> <scripts_dir>
reads  outdir/command_handlers.csv, function_list.csv
writes outdir/definition_fields.csv:
  command, argv_index, column_name, name_votes, base, offset, store_type, transform, case_addr
       outdir/definition_layouts.md  (per base object: offset -> field name list)

Binary side (per DatPlugin switch case, linear scan until the next case):
  argv[k] is [ebx+4k]; `push reg; call _atof|_atol|...` parses it; the result is stored
  by `fstp DWORD/QWORD PTR [r+off]` (float/double) or `mov [r+off], eax/ax/al` (int)
  where r was loaded from [esi+X] (the plugin's current-object pointers, e.g. esi+0x18).
  Values computed from other fields (fmul/fdiv) are recorded with transform='derived'.
Script side: the comment line directly above each call in the dat*.cs files names the
columns (argument order). Votes across all files pick each column's name.
These are reconstructed field names from the game's own data comments, i.e. labels, not
the original C++ member names.
"""
import sys, os, re, csv, glob, collections
od, asm, sd = sys.argv[1:4]
# asm may be a per-case listing (each case disassembled from its own start), which avoids
# linear-sweep desync on the jump tables Borland inlines in the dispatcher
R = lambda f: list(csv.DictReader(open(os.path.join(od, f), encoding='latin-1')))
H = [r for r in R('command_handlers.csv') if r['plugin'] == 'DatPlugin' and r['status'] == 'case']
disp = int(H[0]['dispatcher'], 16)
dlen = next(int(r['length'], 16) for r in R('function_list.csv') if int(r['start'], 16) == disp)
case_addrs = sorted({int(r['case_addr'], 16) for r in H})
fnames = {int(r['start'], 16): r['name'] for r in R('function_list.csv')}

insns = []
for ln in open(asm):
    m = re.match(r'^\s*([0-9a-f]+):\s+(.*)$', ln)
    if m:
        a = int(m.group(1), 16)
        if disp <= a < disp + dlen: insns.append((a, m.group(2).strip()))

PARSERS = {'_atof': 'float', '_atol': 'int', '_atoi': 'int'}
def scan(lo, hi):
    argreg, base, recs = {}, {}, []
    slot_base = {}   # ebp slot -> 'ret:<fn>' object pointer returned by a helper call
    pend = None; st0 = None; eax = None
    for a, t in insns:
        if not (lo <= a < hi): continue
        m = re.match(r'mov\s+(e\w\w),DWORD PTR \[ebx\+0x([0-9a-f]+)\]$', t)
        if m: argreg[m.group(1)] = int(m.group(2), 16) // 4; base.pop(m.group(1), None); continue
        m = re.match(r'mov\s+(e\w\w),DWORD PTR \[esi\+0x([0-9a-f]+)\]$', t)
        if m: base[m.group(1)] = f'esi+{int(m.group(2), 16):#x}'; argreg.pop(m.group(1), None); continue
        m = re.match(r'mov\s+DWORD PTR \[ebp-0x([0-9a-f]+)\],(e\w\w)$', t)   # spill to stack slot
        if m:
            slot = 'ebp-' + m.group(1)
            if m.group(2) == 'eax' and eax and eax[1].startswith('obj:'): slot_base[slot] = eax[1][4:]
            elif m.group(2) in base: slot_base[slot] = base[m.group(2)]
            else: slot_base.pop(slot, None)
            if m.group(2) in argreg: argreg[slot] = argreg[m.group(2)]
            else: argreg.pop(slot, None)
            continue
        m = re.match(r'mov\s+(e\w\w),DWORD PTR \[ebp-0x([0-9a-f]+)\]$', t)   # reload from slot
        if m:
            slot = 'ebp-' + m.group(2)
            if slot in argreg: argreg[m.group(1)] = argreg[slot]
            else: argreg.pop(m.group(1), None)
            base.pop(m.group(1), None)
            if slot in slot_base: base[m.group(1)] = slot_base[slot]
            continue
        m = re.match(r'(?:mov|lea|xor|pop|movsx|movzx)\s+(e\w\w),', t) or re.match(r'pop\s+(e\w\w)$', t)
        if m: argreg.pop(m.group(1), None); base.pop(m.group(1), None)   # register overwritten
        m = re.match(r'push\s+(e\w\w)$', t)
        if m and m.group(1) in argreg: pend = argreg[m.group(1)]; continue
        m = re.match(r'call\s+0x([0-9a-f]+)$', t)
        if m:
            fn = fnames.get(int(m.group(1), 16), m.group(1))
            kind = PARSERS.get(fn)
            if kind == 'float': st0 = (pend, 'float', '')
            elif kind == 'int': eax = (pend, 'int', '')
            elif pend is not None: eax = (pend, 'ret:' + fn, '')
            else: eax = (None, 'obj:ret:' + fn, '')   # helper returning an object pointer
            pend = None; continue
        if re.match(r'f(mul|div|add|sub)', t) and st0: st0 = (st0[0], st0[1], 'scaled'); continue
        if re.match(r'fld\s+DWORD PTR \[e\w\w\+0x[0-9a-f]+\]', t): st0 = (None, 'float', 'derived'); continue
        m = re.match(r'fstp\s+(DWORD|QWORD) PTR \[(e\w\w)(?:\+0x([0-9a-f]+))?\]$', t)
        if m and st0 and m.group(2) in base:
            recs.append((st0[0], base[m.group(2)], int(m.group(3) or '0', 16),
                         'float' if m.group(1) == 'DWORD' else 'double', st0[2] or ('direct' if st0[0] is not None else 'derived')))
            st0 = None; continue
        m = re.match(r'mov\s+(DWORD|WORD|BYTE) PTR \[(e\w\w)(?:\+0x([0-9a-f]+))?\],(eax|ax|al)$', t)
        if m and eax and m.group(2) in base:
            ty = {'DWORD': 'int32', 'WORD': 'int16', 'BYTE': 'int8'}[m.group(1)]
            if eax[1].startswith('ret:'): ty += f' ({eax[1][4:]})'
            recs.append((eax[0], base[m.group(2)], int(m.group(3) or '0', 16), ty, 'direct' if eax[0] is not None else 'derived'))
            continue
    return recs

# script column names
votes = collections.defaultdict(lambda: collections.defaultdict(collections.Counter))
call_rx = re.compile(r'^\s*([A-Za-z]\w*)\s*\(')
for p in glob.glob(os.path.join(sd, 'dat*.cs')):
    lines = open(p, encoding='latin-1').read().split('\n')
    for i, l in enumerate(lines):
        m = call_rx.match(l)
        if not m or i == 0: continue
        prev = lines[i - 1].strip()
        if not prev.startswith('#') and not prev.startswith('//'): continue
        if '\t' in prev and '\t' in l:
            # tab-aligned sheet export: field 0 sits under the command name, field k under argv[k];
            # column names may contain spaces ("Pseudo Mass")
            fields = prev.split('\t')
            if sum(1 for f in fields[1:] if f.strip()) < max(2, 0.6 * (l.count(',') + 1)): continue
            for k, c in enumerate(fields[1:], 1):
                if c.strip().startswith('('): continue   # unit notes like (all_m/s), not a column
                c = re.sub(r'\s+', '_', re.sub(r'[^\w %/]', '', c).strip())
                if c and re.match(r'^[A-Za-z_]', c): votes[m.group(1).lower()][k][c] += 1
            continue
        hdr = re.sub(r'\([^)]*\)', ' ', prev.lstrip('#/'))
        cols = [c for c in hdr.split() if re.match(r'^[A-Za-z_][\w]*$', c)]
        nargs = l.count(',') + 1
        if len(cols) < max(2, 0.6 * nargs): continue   # prose comment, not a column header
        for k, c in enumerate(cols): votes[m.group(1).lower()][k + 1][c] += 1

rows = []
by_cmd = collections.defaultdict(list)
for r in H: by_cmd[int(r['case_addr'], 16)].append(r['command'])
for i, ca in enumerate(case_addrs):
    hi = case_addrs[i + 1] if i + 1 < len(case_addrs) else disp + dlen
    for cmd in by_cmd[ca]:
        for argi, b, off, ty, tr in scan(ca, hi):
            v = votes[cmd.lower()].get(argi) if argi else None
            name = v.most_common(1)[0][0] if v else ''
            rows.append([cmd, argi if argi is not None else '', name,
                         ';'.join(f'{k}:{c}' for k, c in v.most_common(3)) if v else '',
                         b, f'{off:#x}', ty, tr, f'{ca:#x}'])
with open(os.path.join(od, 'definition_fields.csv'), 'w', newline='') as fh:
    w = csv.writer(fh)
    w.writerow(['command', 'argv_index', 'column_name', 'name_votes', 'base', 'offset', 'store_type', 'transform', 'case_addr'])
    w.writerows(rows)
print('field stores', len(rows), 'commands with stores', len({r[0] for r in rows}),
      'named', sum(1 for r in rows if r[2]), 'bases', collections.Counter(r[4] for r in rows).most_common(8))

# ---- readable layout doc ----
OBJ = {'esi+0x18': 'HercDefinition', 'esi+0x1c': 'TankDefinition (also used for drones)',
       'esi+0x20': 'FlyerDefinition', 'esi+0xc': 'current weapon definition',
       'esi+0x3c': 'MountableDefinition (current component)', 'esi+0x10': 'current hard point',
       'esi+0x24': 'SensorDefinition (newSensor)', 'esi+0x28': 'salvage/stash entry',
       'esi+0x40': 'drone explosion data'}
# objects returned by helper calls: name them from definition_ctors.csv when available
_ctp = os.path.join(od, 'definition_ctors.csv')
if os.path.exists(_ctp):
    for _r in csv.DictReader(open(_ctp)):
        OBJ[f"ret:sub_{int(_r['addr'], 16):X}"] = _r['name'].split('::')[0] + f" (built by {_r['addr']})"
OBJ.setdefault('ret:sub_4129F4', 'projectile data, shared by newBullet/newMissile/newEnergy/newBeam/newMine/newBomb (looked up by id via 0x4129F4)')
lay = collections.defaultdict(dict)
for cmd, argi, name, _, b, off, ty, tr, ca in rows:
    o = int(off, 16)
    label = name or (f'argv{argi}' if argi != '' else '(computed)')
    ent = lay[b].setdefault(o, [ty, set(), set()])
    ent[1].add(label if tr != 'scaled' else label + ' (scaled)'); ent[2].add(cmd)
with open(os.path.join(od, 'definition_layouts.md'), 'w') as fh:
    fh.write('# Definition object layouts recovered from DatPlugin handlers\n\n'
             'Offsets are written by the script-command handlers in `DatPlugin`\'s console callback\n'
             '(0x412A80). Field labels come from the column comments in the game\'s own dat*.cs\n'
             'scripts, so they are data labels, not original C++ member names. Gaps are fields the\n'
             'handlers do not write directly (set through helper calls, defaults, or at runtime).\n')
    for b in sorted(lay, key=lambda x: -len(lay[x])):
        fh.write(f'\n## {OBJ.get(b, b)}  (plugin pointer `[{b}]`)\n\n| offset | type | field (script column) | set by |\n|---|---|---|---|\n')
        for o in sorted(lay[b]):
            ty, labels, cmds = lay[b][o]
            fh.write(f'| {o:#05x} | {ty} | {", ".join(sorted(labels))} | {", ".join(sorted(cmds))} |\n')
print('wrote definition_layouts.md')

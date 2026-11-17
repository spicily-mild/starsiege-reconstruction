#!/usr/bin/env python3
"""Map console command ids to handler code via IDA's resolved switch tables.

usage: python3 -I decode_command_handlers.py <outdir> <i64_outdir>
reads  outdir/console_commands.csv, outdir/vtable_slot_names.csv, outdir/function_list.csv,
       i64_outdir/comments.csv (IDA 'jumptable XXXXXXXX case N' repeatable comments)
writes outdir/command_handlers.csv:
  plugin, dispatcher, command_id, command, case_addr, case_shared_with, status
For each plugin whose vtable slot 3 registers commands (init), slot 0 is taken as the
console callback (checked: HercPlugin slot 0 = sub_4A8E04 holds HercPlugin's command
strings). Its switch-table cases are matched to registration ids. A case address is a
label inside the callback, not a separate function. status:
  case      id found as a switch case
  no-case   id registered but no table case found (likely a compare chain or the
            default path; resolve by hand)
"""
import sys, os, csv, re, collections, bisect
od, io = sys.argv[1], sys.argv[2]
R = lambda p: list(csv.DictReader(open(p, encoding='latin-1')))
fl = sorted((int(r['start'], 16), int(r['length'], 16), r['name']) for r in R(os.path.join(od, 'function_list.csv')))
starts = [a for a, _, _ in fl]
def func_of(a):
    i = bisect.bisect_right(starts, a) - 1
    return starts[i] if i >= 0 and a < fl[i][0] + fl[i][1] else None

# switch cases per function: {func: {case_value: case_addr}}
cases = collections.defaultdict(dict); defaults = {}
crx = re.compile(r'^jumptable ([0-9A-F]{8}) (.*)$')
for c in R(os.path.join(io, 'comments.csv')):
    m = crx.match(c['text'])
    if not m: continue
    ea = int(c['ea'], 16); f = func_of(int(m.group(1), 16))
    if f is None: continue
    for part in re.split(r',\s*', m.group(2)):
        part = part.strip()
        if 'default' in part: defaults[f] = ea; part = part.replace('default case', '').strip()
        part = re.sub(r'^cases?\s*', '', part)
        for tok in re.findall(r'-?\d+(?:-\d+)?', part):
            if re.match(r'^\d+-\d+$', tok):
                lo, hi = map(int, tok.split('-'))
                for v in range(lo, hi + 1): cases[f][v] = ea
            else: cases[f][int(tok)] = ea

slots = collections.defaultdict(dict)
for r in R(os.path.join(od, 'vtable_slot_names.csv')):
    slots[r['class']][int(r['slot'])] = int(r['func'], 16)
regs = collections.defaultdict(list)
for r in R(os.path.join(od, 'console_commands.csv')):
    if r['id'] != '': regs[int(r['register_func'], 16)].append((int(r['id']), r['name']))

rows = []; summary = []
for cls, s in slots.items():
    init = s.get(3)
    if init not in regs or 0 not in s: continue
    disp = s[0]
    cs = cases.get(disp, {})
    by_addr = collections.defaultdict(list)
    for cid, nm in regs[init]:
        if cid in cs: by_addr[cs[cid]].append(nm)
    hit = 0
    for cid, nm in regs[init]:
        if cid in cs:
            hit += 1
            others = [x for x in by_addr[cs[cid]] if x != nm]
            rows.append([cls, f'{disp:#x}', cid, nm, f'{cs[cid]:#x}', ';'.join(others), 'case'])
        else:
            rows.append([cls, f'{disp:#x}', cid, nm, '', '', 'no-case'])
    summary.append((cls, f'{disp:#x}', len(regs[init]), hit, len(cs)))
with open(os.path.join(od, 'command_handlers.csv'), 'w', newline='') as fh:
    w = csv.writer(fh)
    w.writerow(['plugin', 'dispatcher', 'command_id', 'command', 'case_addr', 'case_shared_with', 'status'])
    w.writerows(sorted(rows, key=lambda r: (r[0], r[2])))
for s in sorted(summary, key=lambda x: -x[2]):
    print(f'{s[0]:28s} dispatcher {s[1]}  commands {s[2]:4d}  matched to cases {s[3]:4d}  (table cases {s[4]})')
print('total', len(rows), 'matched', sum(1 for r in rows if r[6] == 'case'))

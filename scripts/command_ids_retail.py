#!/usr/bin/env python3
"""Read the retail 1.000 console-command id of every addCommand call and add it as a column (command_id_retail).

usage: .venv/bin/python -I scripts/command_ids_retail.py [--write]
For each register function of tables/console_commands_retail.csv (register_func_retail) it disassembles the function up to its
`ret` and pairs every call of CMDConsole::addCommand (0x5d4620, 0x5d4658) with the last `mov edx, N` / `xor edx, edx` (the id) and
`mov ecx, STR` (the name string) before it; rows pair BY NAME (call_site_retail is one call off in HercPlugin's init). A register
function with no retail address falls back to the one `mov ecx, STR` + addCommand on the name's string. Without --write: counts
and every row not read. --write: column `command_id_retail` in console_commands_retail.csv and command_handlers_retail.csv (joined
on command name + 1.004 id; the `command_id` / `id` columns stay the 1.004 ids).
Why: command_id is the 1.004 id (ESBasePlugin 154 of 165 one too high; HercPlugin 1.000 id 20 is dropPod), N-065/N-066.
Gate (133rd, 2026-11-30): 191 of 191 addCommand ids of the swapped inits (fearPlugin_p1 165, FearDynamicDataPlugin_p1 22,
hercPlugin_p1 4) agree, 0 disagree; every id's name string is checked; 0x4aef41 dropPod = 20. 595 of 652 rows read; the 57 left
are commands whose strings are not in the 1.000 exe (ME::, LS::, unFocusCamera, ...) and one empty name. Rerun by retail_tables.py."""
import sys, os, csv, struct
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c

exe = c.load_exe()
import capstone
cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
ADD = {0x5d4620, 0x5d4658}                       # CMDConsole::addCommand, both forms (function_names_retail)
size = {}
for r in csv.reader(open(os.path.join(ROOT, 'tables/function_names_retail.csv'), encoding='latin-1')):
    if r and r[0].startswith('0x') and r[1].isdigit(): size[int(r[0], 16)] = int(r[1])
def cstr(a):
    b = c.retail_bytes(exe, a, 80) or b''
    return b.split(b'\0')[0].decode('latin-1')

def scan(func):
    """every addCommand call of a retail register function: {name: id}, plus names seen twice"""
    out = {}; dup = set(); edx = ecx = None
    b = c.retail_bytes(exe, func, max(size.get(func, 0), 0x2000))   # recorded sizes can be short (NetPlugin::init 80 B): stop at ret
    for i in cs.disasm(b, func):
        if i.mnemonic == 'ret': break
        if i.mnemonic == 'mov' and i.op_str.startswith('edx, ') and i.op_str[5:6].isdigit():
            edx = int(i.op_str[5:], 0)              # capstone prints small immediates in decimal
        elif i.mnemonic == 'xor' and i.op_str == 'edx, edx': edx = 0
        elif i.mnemonic == 'mov' and i.op_str.startswith('ecx, 0x'): ecx = int(i.op_str.split(', ')[1], 16)
        elif i.mnemonic == 'call':
            if i.op_str.startswith('0x') and int(i.op_str, 16) in ADD and edx is not None and ecx:
                nm = cstr(ecx)
                if nm in out: dup.add(nm)
                out[nm] = edx
            edx = ecx = None
    return out, dup

import re
img = exe[0]
def file_to_va(off):
    for b, sz, rp in exe[1]:
        if rp <= off < rp + sz: return b + off - rp
def by_string(name):
    """fallback for a register function with no retail address: the one `mov ecx, STR` + addCommand call on the name's string"""
    hits = set()
    for m in re.finditer(re.escape(b'\0' + name.encode('latin-1') + b'\0'), img):
        va = file_to_va(m.start() + 1)
        if va is None: continue
        for k in re.finditer(re.escape(b'\xb9' + struct.pack('<I', va)), img):
            a = file_to_va(k.start())
            if a is None: continue
            edx = None
            for i in cs.disasm(c.retail_bytes(exe, a, 24), a):
                if i.mnemonic == 'mov' and i.op_str.startswith('edx, ') and i.op_str[5:6].isdigit(): edx = int(i.op_str[5:], 0)
                elif i.mnemonic == 'xor' and i.op_str == 'edx, edx': edx = 0
                elif i.mnemonic == 'call':
                    if i.op_str.startswith('0x') and int(i.op_str, 16) in ADD and edx is not None: hits.add(edx)
                    break
    return hits.pop() if len(hits) == 1 else None
nstr = [0]
P = os.path.join(ROOT, 'tables/console_commands_retail.csv')
rows = list(csv.DictReader(open(P, encoding='latin-1')))
fields = list(rows[0].keys())
scans = {}
for r in rows:
    f = r['register_func_retail']
    if f and f not in scans: scans[f] = scan(int(f, 16))
bad = []; n = moved = 0
for r in rows:
    r['command_id_retail'] = ''
    f = r['register_func_retail']
    if not f:
        cid = by_string(r['name'])
        if cid is None: bad.append(('no retail register function, no single addCommand on its string', r)); continue
        r['command_id_retail'] = str(cid); n += 1; nstr[0] += 1
        if r['id'] != '' and int(r['id']) != cid: moved += 1
        continue
    ids, dup = scans[f]
    if r['name'] in dup: bad.append(('name registered twice', r)); continue
    if r['name'] not in ids: bad.append(('name not registered in 1.000 function', r)); continue
    r['command_id_retail'] = str(ids[r['name']]); n += 1
    if r['id'] != '' and int(r['id']) != ids[r['name']]: moved += 1
seen = {(r['register_func_retail'], r['name']) for r in rows}
extra = [(f, nm, i) for f, (ids, _) in scans.items() for nm, i in ids.items() if (f, nm) not in seen]
print('console_commands_retail: %d rows, %d ids read from 1.000 (%d register functions scanned, %d by string reference), %d differ from the 1.004 id, %d not read'
      % (len(rows), n, len(scans), nstr[0], moved, len(bad)))
for why, r in bad: print('  NOT READ (%s)  %s %s %s' % (why, r['register_func'], r['register_func_retail'], r['name']))
for e in extra: print('  IN 1.000 ONLY (no table row)  %s %s id %d' % e)

H = os.path.join(ROOT, 'tables/command_handlers_retail.csv')
hrows = list(csv.DictReader(open(H, encoding='latin-1')))
hfields = list(hrows[0].keys())
# plugin -> register func: the 1.004 dispatcher table pairs a plugin with its init; join by name inside the same register func
byname = {}
for r in rows:
    if r['command_id_retail'] != '': byname.setdefault((r['register_func'], r['name']), r['command_id_retail'])
reg_of = {}
for r in rows: reg_of.setdefault(r['name'], set()).add(r['register_func'])
# a handler row's register func: the one whose 1.004 id and name both match
hn = 0; hmiss = []
for r in hrows:
    r['command_id_retail'] = ''
    cands = [x for x in rows if x['name'] == r['command'] and x['id'] == r['command_id'] and x['command_id_retail'] != '']
    ids = {x['command_id_retail'] for x in cands}
    if len(ids) == 1: r['command_id_retail'] = ids.pop(); hn += 1
    else: hmiss.append((r['plugin'], r['command'], len(cands)))
print('command_handlers_retail: %d rows, %d given a 1.000 id, %d left empty' % (len(hrows), hn, len(hmiss)))
for m in hmiss: print('  EMPTY %s %s (%d candidate registrations)' % m)

if '--write' in sys.argv:
    for path, rs, fs in ((P, rows, fields), (H, hrows, hfields)):
        if 'command_id_retail' not in fs: fs = fs[:fs.index('command_id') + 1 if 'command_id' in fs else fs.index('id') + 1] + ['command_id_retail'] + [f for f in fs[fs.index('command_id') + 1 if 'command_id' in fs else fs.index('id') + 1:] if f != 'command_id_retail']
        with open(path, 'w', newline='', encoding='latin-1') as f:
            w = csv.DictWriter(f, fieldnames=fs, lineterminator='\n'); w.writeheader(); w.writerows(rs)
    print('written')

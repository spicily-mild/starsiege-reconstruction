#!/usr/bin/env python3
"""dc_skel 2026-12-03: case table of DatPlugin::consoleCallback 0x41092c (map of 2026-11-30, jump table 0x410950, 121 entries).
usage (repo root): .venv/bin/python -I recon/program/tools_dc_skel/cases_csv.py   -> recon/notes/datplug_cases_2026-12-03.csv
Same columns as fearplug_cases_2026-12-03.csv (case.py reads columns by position)."""
import re, csv, sys, struct
sys.path.insert(0, 'scripts')
import calibrate as c
MAP = 'recon/notes/switch_maps_2026-11-30/DatPlugin_0x41092c.txt'
TB = struct.unpack('<121I', c.retail_bytes(c.load_exe(), 0x410950, 121 * 4))
DEFAULT = 0x418881
END = 0x4188d4
ADDRS = sorted(set(TB) | {DEFAULT, END})
rows = []
for l in open(MAP):
    m = re.match(r'^([\d,]+)\s+(\S.*?)\s{2,}(\d+)\s+(\d+)\s+(.*)$', l.rstrip('\n'))
    if not m: continue
    vals, name, size, tot, rest = m.groups()
    callees, _, strs = rest.partition(' | ')
    strl = re.findall(r'"([^"]*)"', strs)
    v0 = int(vals.split(',')[0]); a = TB[v0]
    nx = [x for x in ADDRS if x > a][0]
    ids = [i for i in range(121) if TB[i] == a]
    rows.append([','.join(map(str, ids)), name, '0x%x' % a, str(nx - a), tot, callees.strip(), '|'.join(strl)])
rows.sort(key=lambda r: int(r[2], 16))
w = csv.writer(open('recon/notes/datplug_cases_2026-12-03.csv', 'w', newline=''))
w.writerow(['case_values', 'command_1000_name_from_init', 'source_order(address order)', 'retail_start', 'bytes', 'running_total_in_value_order(map of 2026-11-30)', 'callees', 'strings'])
for i, r in enumerate(rows): r.insert(2, i + 1)
w.writerows(rows)
tb = set(TB)
print(len(rows), 'rows; table values covered', sum(len(r[0].split(',')) for r in rows), 'of 121 (the rest = default)')
print('default ids:', [i for i in range(121) if TB[i] == DEFAULT])

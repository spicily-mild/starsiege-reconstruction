#!/usr/bin/env python3
"""Join the scripting agent's command reference (argument counts, usage texts, stock-script call counts) to retail 1.000 addresses.

Usage: python3 -I scripts/cs_reference_join.py REF.csv [OUT.csv]
  REF.csv  cs_command_reference.csv of the scripting agent (inbox copy: data/inbox_extract/scripting/claude_ss_skill/starsiege/docs/)
  OUT.csv  default tables/cs_command_reference_retail.csv
Adds per command: plugin, dispatcher_retail and case_addr_retail (tables/command_handlers_retail.csv), register call_site_retail
(tables/console_commands_retail.csv), and name_in_1000 = y/n (the name as a NUL-terminated string in the retail exe, any case).
The reference was made against 1.004 and the stock scripts; its counts are evidence for names and argument counts (guesses with a
confidence), not truth. Prints coverage per plugin. Future uses: re-run on each new inbox snapshot; `grep` a handler's retail
address in OUT to get argc and usage before reconstructing a plugin's command switch (DatPlugin 0x41092c, ESBasePlugin 0x4afd38).
"""
import sys, csv, collections
rd = lambda p: list(csv.DictReader(open(p, newline='', encoding='utf-8', errors='replace')))
ref = rd(sys.argv[1]); out = sys.argv[2] if len(sys.argv) > 2 else 'tables/cs_command_reference_retail.csv'
ch = {}
for r in rd('tables/command_handlers_retail.csv'): ch.setdefault(r['command'].lower(), r)
cc = {}
for r in rd('tables/console_commands_retail.csv'): cc.setdefault(r['name'].lower(), r)
exe = open('data/builds/Starsiege_1000_retail.exe', 'rb').read().lower()
cols = list(ref[0].keys()) + ['plugin', 'dispatcher_retail', 'case_addr_retail', 'call_site_retail', 'name_in_1000']
st = collections.defaultdict(lambda: [0, 0, 0, 0])
with open(out, 'w', newline='') as fh:
    w = csv.DictWriter(fh, cols, lineterminator='\n'); w.writeheader()
    for r in ref:
        n = r['name'].lower(); h = ch.get(n, {}); c = cc.get(n, {})
        r = dict(r, plugin=h.get('plugin', ''), dispatcher_retail=h.get('dispatcher_retail', ''), case_addr_retail=h.get('case_addr_retail', ''),
                 call_site_retail=c.get('call_site_retail', ''), name_in_1000='y' if b'\0' + n.encode('latin-1', 'replace') + b'\0' in exe else 'n')
        w.writerow(r)
        s = st[r['plugin'] or r['registered_by'] or '(none)']
        s[0] += 1; s[1] += bool(r['case_addr_retail']); s[2] += bool(r['min_args'].strip() or r['argc_seen(argc:count)'].strip()); s[3] += r['name_in_1000'] == 'y'
print('%d rows -> %s' % (len(ref), out))
print('plugin                 cmds  retail-case  argc-evidence  name-in-1.000')
for p, v in sorted(st.items(), key=lambda x: -x[1][0])[:12]: print('%-22s %4d %8d %12d %12d' % (p[:22], *v))
print('total: retail case %d, argc evidence %d, name in 1.000 exe %d' % tuple(sum(v[i] for v in st.values()) for i in (1, 2, 3)))

#!/usr/bin/env python3
"""Join the scripting agent's command reference (argument counts, usage texts, stock-script call counts) to retail 1.000 addresses.

Usage: python3 -I scripts/cs_reference_join.py REF.csv [OUT.csv]
  REF.csv  cs_command_reference.csv of the scripting agent (inbox copy: data/inbox_extract/scripting/claude_ss_skill/starsiege/docs/)
  OUT.csv  default tables/cs_command_reference_retail.csv
Adds per command: plugin, dispatcher_retail and case_addr_retail (tables/command_handlers_retail.csv), register call_site_retail
(tables/console_commands_retail.csv), name_in_1000 = y / part / n (y: the name is a whole NUL-terminated string in the retail exe, any case;
part: only inside a longer string; n: nowhere) and sweep_1000 = known / unknown / mixed / not called (the scripting project's in-game
command sweep on retail 1.000, tables/from_lab_command_sweep.csv (the lab publishes it since 2026-11-22; before: from_scripting_): the ground truth; the static column was wrong for 75 `Ted::`
names on 2026-11-20, which a whole-string search does not see).
The reference was made against 1.004 and the stock scripts; its counts are evidence for names and argument counts (guesses with a
confidence), not truth. Prints coverage per plugin. Future uses: re-run on each new inbox snapshot; `grep` a handler's retail
address in OUT to get argc and usage before reconstructing a plugin's command switch (DatPlugin 0x41092c, ESBasePlugin 0x4afd38).
"""
import os, sys, csv, collections
rd = lambda p: list(csv.DictReader(open(p, newline='', encoding='utf-8', errors='replace')))
ref = rd(sys.argv[1]); out = sys.argv[2] if len(sys.argv) > 2 else 'tables/cs_command_reference_retail.csv'
ch = {}
for r in rd('tables/command_handlers_retail.csv'): ch.setdefault(r['command'].lower(), r)
cc = {}
for r in rd('tables/console_commands_retail.csv'): cc.setdefault(r['name'].lower(), r)
exe = open('data/builds/Starsiege_1000_retail.exe', 'rb').read().lower()
sw = {}                      # the scripting project's command sweep on retail 1.000 (R-016): ground truth where it exists
SWEEP = next((t for t in ('tables/from_lab_command_sweep.csv', 'tables/from_scripting_command_sweep.csv') if os.path.exists(t)), None)   # the lab's copy once it
if SWEEP:                                                                                    # publishes it (owner, 2026-11-22: one writer per run table)
    for r in rd(SWEEP):
        if r.get('exe_version', '').startswith('1.000'): sw.setdefault(r['name'].lower(), {})[r.get('mode') or 'server'] = r['answer']
def swept(n):
    a = sw.get(n)
    if not a: return ''
    v = set(a.values()) - {'not called'}
    return 'unknown' if v == {'unknown'} else 'known' if v and 'unknown' not in v else 'mixed' if v else 'not called'
def present(n):              # y = a whole NUL-terminated string; part = only inside a longer string (a usage text); n = nowhere.
                             # Neither part nor n proves absence: TedPlugin builds its names at run time ("%s%s" of "Ted::" and the short name)
    b = n.encode('latin-1', 'replace')
    return 'y' if b'\0' + b + b'\0' in exe else 'part' if b in exe else 'n'
cols = list(ref[0].keys()) + ['plugin', 'dispatcher_retail', 'case_addr_retail', 'call_site_retail', 'name_in_1000', 'sweep_1000']
st = collections.defaultdict(lambda: [0, 0, 0, 0])
with open(out, 'w', newline='') as fh:
    w = csv.DictWriter(fh, cols, lineterminator='\n'); w.writeheader()
    for r in ref:
        n = r['name'].lower(); h = ch.get(n, {}); c = cc.get(n, {})
        r = dict(r, plugin=h.get('plugin', ''), dispatcher_retail=h.get('dispatcher_retail', ''), case_addr_retail=h.get('case_addr_retail', ''),
                 call_site_retail=c.get('call_site_retail', ''), name_in_1000=present(n), sweep_1000=swept(n))
        w.writerow(r)
        s = st[r['plugin'] or r['registered_by'] or '(none)']
        s[0] += 1; s[1] += bool(r['case_addr_retail']); s[2] += bool(r['min_args'].strip() or r['argc_seen(argc:count)'].strip()); s[3] += r['name_in_1000'] == 'y'
print('%d rows -> %s' % (len(ref), out))
print('plugin                 cmds  retail-case  argc-evidence  name-in-1.000')
for p, v in sorted(st.items(), key=lambda x: -x[1][0])[:12]: print('%-22s %4d %8d %12d %12d' % (p[:22], *v))
print('total: retail case %d, argc evidence %d, name in 1.000 exe %d' % tuple(sum(v[i] for v in st.values()) for i in (1, 2, 3)))

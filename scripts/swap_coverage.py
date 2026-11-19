"""Bytes of game code/data that come from source in the last integration relink (work/m4/all.log, written by tools/check_state --full).
usage: python3 -I scripts/swap_coverage.py [work/m4/all.log]"""
import re, sys
import os
M4R = os.environ.get('SS_WORK', 'work/m4').rstrip('/')   # per-agent work folder (HARNESS: parallel agents)
TEXT0, TEXT1 = 0x401108, 0x6a6684          # game code (as tu_report.py)
DATA0, DATA1 = 0x6b47e4, 0x71abfc          # game data (delink_retail.py: after the startup table and c0w32 data, up to the first library data)
log = sys.argv[1] if len(sys.argv) > 1 else M4R + '/all.log'
t = d = n = 0
for l in open(log, errors='replace'):
    m = re.match(r'SWAP (\S+): text \[0x([0-9a-f]+), 0x([0-9a-f]+)\) data (?:\[0x([0-9a-f]+), 0x([0-9a-f]+)\)|none|None)', l)
    if not m: continue
    n += 1; t += int(m.group(3), 16) - int(m.group(2), 16)
    if m.group(4): d += int(m.group(5), 16) - int(m.group(4), 16)
print('%d files: %d B = %.2f%% of game code, %d B = %.2f%% of game data from source' % (n, t, 100 * t / (TEXT1 - TEXT0), d, 100 * d / (DATA1 - DATA0)))

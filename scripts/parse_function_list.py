#!/usr/bin/env python3
"""Parse the IDA function list exported as OpenOffice XHTML.

usage: python3 -I parse_function_list.py <list.html> <out.csv>
Start/Length/Locals cells are hex even when the spreadsheet stripped leading
zeros and right-aligned them as numbers (e.g. "46" means 0x46; checked against
the next function's start).
out.csv: name,start,length,end,locals,extra_cols
"""
import sys, re, csv, html
src = open(sys.argv[1], encoding='utf-8').read()
rows = []
for tr in re.finditer(r'<tr[^>]*>(.*?)</tr>', src, re.S):
    cells = [html.unescape(re.sub(r'<[^>]+>', '', c)).strip()
             for c in re.findall(r'<td[^>]*>(.*?)</td>', tr.group(1), re.S)]
    if len(cells) < 3 or not cells[0] or cells[0] == 'Function name': continue
    try:
        start = int(cells[1], 16); length = int(cells[2], 16)
    except ValueError:
        continue
    rows.append((cells[0], start, length, cells[3] if len(cells) > 3 else '', '|'.join(cells[4:])))
with open(sys.argv[2], 'w', newline='') as fh:
    w = csv.writer(fh); w.writerow(['name', 'start', 'length', 'end', 'locals', 'extra'])
    for n, s, l, lo, ex in rows:
        w.writerow([n, f'{s:#x}', f'{l:#x}', f'{s + l:#x}', lo, ex])
print('functions', len(rows))

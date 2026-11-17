#!/usr/bin/env python3
"""Extract TedPlugin command registrations made through its helper (0x67A284).

usage: python3 -I extract_ted_commands.py <exe> <outdir> <listing.asm> [helper_hex]
Pattern (TedPlugin::init at 0x6794A4):
    mov edx,<name str>; mov ecx,<usage str>; push <help str>; push 0
    push DWORD PTR ds:X+8; push DWORD PTR ds:X+4; push DWORD PTR ds:X   (Borland member pointer)
    call 0x67A284
The member pointer's first dword at X is the handler's address.
writes outdir/ted_commands.csv: name, error_msg, usage, handler, handler_list_name, call_site
(ecx carries the failure message, the pushed string the usage text)
"""
import sys, os, re, csv, struct
exe, od, asm = sys.argv[1:4]
helper = int(sys.argv[4], 16) if len(sys.argv) > 4 else 0x67a284
d = open(exe, 'rb').read()
DVA, DOFF, DSZ = 0x6d7000, 0x2d5c00, 0x6ea00
def u32(v): return struct.unpack_from('<I', d, v - DVA + DOFF)[0] if DVA <= v < DVA + DSZ else None
def cstr(v):
    if not (DVA <= v < DVA + DSZ): return ''
    o = v - DVA + DOFF; z = d.index(b'\0', o); return d[o:z].decode('latin-1')
names = {int(r['start'], 16): r['name'] for r in csv.DictReader(open(os.path.join(od, 'function_list.csv')))}
rows = []; edx = ecx = None; pushes = []
for ln in open(asm):
    m = re.match(r'^\s*([0-9a-f]+):\s+(.*)$', ln)
    if not m: continue
    a, t = int(m.group(1), 16), m.group(2)
    mm = re.match(r'mov\s+(edx|ecx),0x([0-9a-f]+)$', t)
    if mm:
        if mm.group(1) == 'edx': edx = int(mm.group(2), 16)
        else: ecx = int(mm.group(2), 16)
        continue
    mm = re.match(r'push\s+(?:DWORD PTR ds:)?0x([0-9a-f]+)$', t)
    if mm: pushes.append((int(mm.group(1), 16), 'ds:' in t)); continue
    if t == f'call   {helper:#x}':
        mp = [v for v, isds in pushes if isds]
        help_s = next((cstr(v) for v, isds in reversed(pushes) if not isds and cstr(v)), '')
        h = u32(min(mp)) if mp else None
        rows.append([cstr(edx) if edx else '', cstr(ecx) if ecx else '', help_s,
                     f'{h:#x}' if h else '', names.get(h, '') if h else '', f'{a:#x}'])
        edx = ecx = None; pushes = []
        continue
    if t.startswith(('call', 'ret')): edx = ecx = None; pushes = []
with open(os.path.join(od, 'ted_commands.csv'), 'w', newline='') as fh:
    w = csv.writer(fh); w.writerow(['name', 'error_msg', 'usage', 'handler', 'handler_list_name', 'call_site']); w.writerows(rows)
print('ted registrations', len(rows), 'with handler', sum(1 for r in rows if r[3]))

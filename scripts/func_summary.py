"""Summarise one retail 1.000 function: string references and calls in address order (analysis aid).
usage (any directory): python3 -I scripts/func_summary.py <start_hex> [end_hex] [--exe PATH]
Default exe: data/builds/Starsiege_1000_retail.exe (the matching target). Names: tables/function_names_retail.csv
(guesses unless the method says verified), else tables/match_status.csv; extent: work/out1000/function_list.csv."""
import sys, re, csv, struct, subprocess, os
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
args = sys.argv[1:]
exe = ROOT + '/data/builds/Starsiege_1000_retail.exe'
if '--exe' in args:
    i = args.index('--exe'); exe = args[i + 1]; del args[i:i + 2]
d = open(exe, 'rb').read()
pe = struct.unpack_from('<I', d, 0x3c)[0]; n = struct.unpack_from('<H', d, pe + 6)[0]
opt = struct.unpack_from('<H', d, pe + 20)[0]; ib = struct.unpack_from('<I', d, pe + 52)[0]
secs = []
for i in range(n):
    o = pe + 24 + opt + 40 * i; vs, va, _, raw = struct.unpack_from('<IIII', d, o + 8); secs.append((ib + va, vs, raw))
def s(a):
    for b, vs, raw in secs:
        if b <= a < b + vs:
            off = raw + a - b; e = d.find(b'\0', off, off + 200)
            if e < 0: return None
            try: t = d[off:e].decode('ascii')
            except UnicodeDecodeError: return None
            return t if len(t) >= 2 and t.isprintable() else None
size, name = {}, {}
for r in csv.DictReader(open(ROOT + '/tables/function_names_retail.csv')):
    a = int(r['addr'], 16); name[a] = r['best_name']
    if r.get('size'): size[a] = int(r['size'], 0)
for r in csv.DictReader(open(ROOT + '/tables/match_status.csv')):   # matched functions: names from the relinked recon
    a = int(r['addr'], 16)
    if r['name'] and not name.get(a): name[a] = r['name']
fl = ROOT + '/work/out1000/function_list.csv'
if os.path.exists(fl):
    for r in csv.DictReader(open(fl)):
        size.setdefault(int(r['start'], 16), int(r['length'], 16))
start = int(args[0], 16)
end = int(args[1], 16) if len(args) > 1 else start + size[start]
print(f'# {start:#x}-{end:#x} {name.get(start, "")}')
out = subprocess.run(['objdump', '-d', '-M', 'intel', '--no-show-raw-insn', f'--start-address={start:#x}',
                      f'--stop-address={end:#x}', exe], capture_output=True, text=True).stdout
for l in out.split('\n'):
    m = re.match(r'\s+([0-9a-f]+):\s+(.*)', l)
    if not m: continue
    ins = m.group(2)
    if ins.startswith('call'):
        t = re.search(r'0x([0-9a-f]+)', ins)
        print(f'{m.group(1)}  call {"0x" + t.group(1).lstrip("0")} {name.get(int(t.group(1), 16), "")}' if t else f'{m.group(1)}  {ins}')
        continue
    for t in re.findall(r'0x([0-9a-f]{6})\b', ins):
        x = s(int(t, 16))
        if x: print(f'{m.group(1)}  str  {x!r}')

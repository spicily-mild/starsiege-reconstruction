"""tryv.py VARIANTS FILE FUNCREGEX : like scripts/try_variants.py but without the check_state lock test (port_file does not need it).
Run from the repo root with SS_WORK=work/combo SS_SWAPS=work/combo/swaps.txt. Variants file format as try_variants.py (@@ old / @@ label)."""
import os, re, subprocess, sys
vf, path, rx = sys.argv[1:4]
blocks = []; cur = None
for line in open(vf).read().split('\n'):
    if line.startswith('@@ '):
        cur = [line[3:].strip(), []]; blocks.append(cur)
    elif cur is not None: cur[1].append(line)
blocks = [(l, '\n'.join(b).strip('\n')) for l, b in blocks]
orig = open(path).read()
old = blocks[0][1]
assert orig.count(old) == 1, 'old snippet count %d' % orig.count(old)
name = os.path.basename(path)[:-4]
try:
    for lab, txt in blocks:
        open(path, 'w').write(orig.replace(old, txt))
        r = subprocess.run(['../.venv/bin/python', '-I', '../scripts/port_file.py', name, '--all'], cwd='work', capture_output=True, text=True)
        rows = [l for l in r.stdout.split('\n') if re.search(rx, l)]
        print('==', lab); print('\n'.join(x[:190] for x in rows) or r.stdout[-400:])
finally:
    open(path, 'w').write(orig)

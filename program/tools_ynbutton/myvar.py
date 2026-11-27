"""ynbutton helper: try_variants without the check_state lock test (port_file only reads my SS_WORK). usage: myvar.py FILE VARIANTS REGEX"""
import sys, subprocess, os
path, vfile, rx = sys.argv[1:4]
orig = open(path, encoding='latin-1').read()
blocks = []; cur = None
for line in open(vfile, encoding='latin-1').read().split('\n'):
    if line.startswith('@@ '): cur = [line[3:].strip(), []]; blocks.append(cur)
    elif cur is not None: cur[1].append(line)
blocks = [(l, '\n'.join(b).strip('\n')) for l, b in blocks]
old = blocks[0][1]; assert orig.count(old) == 1, 'old block not found once'
try:
    for lab, txt in blocks[1:]:
        open(path, 'w', encoding='latin-1').write(orig.replace(old, txt))
        out = subprocess.run(['.venv/bin/python', '-I', 'scripts/port_file.py', path], capture_output=True, text=True).stdout
        rows = [r for r in out.split('\n') if __import__('re').search(rx, r)]
        print('==', lab); [print('  ', r[:200]) for r in rows] or print('   (no row: EXACT or failed)', out.strip().split('\n')[0][:150])
finally:
    open(path, 'w', encoding='latin-1').write(orig)

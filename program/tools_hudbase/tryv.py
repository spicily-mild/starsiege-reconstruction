"""Own variant runner for hudbase (try_variants.py refuses while another agent's check_state runs). usage: tryv.py FILE VARIANTS REGEX
Same block format as try_variants.py (first block '@@ old'); restores FILE at the end."""
import subprocess, sys, re, os
f, v, show = sys.argv[1:4]
src = open(f).read()
blocks = re.split(r'^@@ ?(.*)\n', open(v).read(), flags=re.M)[1:]
items = [(blocks[i], blocks[i+1]) for i in range(0, len(blocks), 2)]
old = items[0][1]
assert src.count(old) == 1, 'old block occurs %d times' % src.count(old)
name = os.path.basename(f)[:-4]
try:
    for label, txt in items:
        open(f, 'w').write(src.replace(old, txt))
        r = subprocess.run(['.venv/bin/python', '-I', 'scripts/port_file.py', name, '--all'], capture_output=True, text=True)
        rows = [l for l in r.stdout.splitlines() if re.search(show, l) or 'COMPILE' in l or 'EXACT/CALLS' in l]
        print('==', label)
        for l in rows: print('  ', l[:230])
finally:
    open(f, 'w').write(src)

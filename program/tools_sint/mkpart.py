"""sint helper: cut partial files out of recon/program/code/staticInterior.cpp (or another draft: DRAFT=name) by retail address markers (`// 0xADDR (` lines).
usage: python3 -I recon/program/tools_sint/mkpart.py OUT.cpp "first-line comment" ADDR [ADDR ...] [+HELPER ...]
 each ADDR names the block that starts at the line `// 0xADDR (` and runs to the next block start; a HELPER (+substring of a marker line) block is copied first."""
import sys, re, os
ROOT = '/home/olli/claude/transfer/linux_kit/starsiege/'
draft = os.environ.get('DRAFT', 'staticInterior')
lines = open(ROOT + 'recon/program/code/%s.cpp' % draft).read().split('\n')
out, comment = sys.argv[1:3]
args = sys.argv[3:]
start = re.compile(r'^// (0x[0-9a-f]{6} \(|helper:)')
last_inc = max(i for i, l in enumerate(lines) if l.startswith('#include'))
first_code = next(i for i, l in enumerate(lines) if i > last_inc and start.match(l))
head = [l for l in lines[:first_code] if l.startswith('#include')]
pre = []     # shared declarations between the includes and the first block (kept in every part)
k = max(i for i, l in enumerate(lines[:first_code]) if l.startswith('#include')) + 1
pre = lines[k:first_code]
def block(first):
    k = first + 1
    while k < len(lines) and not start.match(lines[k]):
        k += 1
    return lines[first:k]
def find(key):
    for i, l in enumerate(lines):
        if start.match(l) and key in l:
            return i
    raise SystemExit('marker not found ' + key)
body = []
for a in args:
    if a.startswith('+'):
        body += block(find(a[1:]))
    else:
        body += block(find('// 0x' + a + ' ('))
text = '// ' + comment + '\n' + '\n'.join(head) + '\n' + '\n'.join(l for l in pre if not l.startswith('//')) + '\n' + '\n'.join(body).rstrip() + '\n'
open(ROOT + out, 'w').write(text)
print(out, len(text))

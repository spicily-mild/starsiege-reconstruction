"""sshape3 helper: cut partial files out of recon/program/code/staticShape_p3.cpp by retail address markers (`// 0xADDR (` comment lines).
usage: python3 -I recon/program/tools_sshape3/mkpart.py OUT.cpp "first-line comment" ADDR [ADDR ...] [+HELPER ...]
 each ADDR names the block that starts at the line `// 0xADDR (` and runs to the next block start (`// 0x...... (`, `// retail reads`, `// the registration object`);
 a HELPER (+substring of its first comment line, e.g. +'retail reads') block is copied in front. Blocks are written in the order given.
 The include lines of the draft are copied as they are (a part may need fewer; edit by hand)."""
import sys, re
ROOT = '/home/olli/claude/transfer/linux_kit/starsiege/'
lines = open(ROOT + 'recon/program/code/staticShape_p3.cpp').read().split('\n')
out, comment = sys.argv[1:3]
args = sys.argv[3:]
start = re.compile(r'^// (0x[0-9a-f]{6} \(|retail reads the terrain|the registration object)')
inc = [l for l in lines if l.startswith('#include')]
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
text = '// ' + comment + '\n' + '\n'.join(inc) + '\n\n' + '\n'.join(body).rstrip() + '\n'
open(ROOT + out, 'w').write(text)
print(out, len(text))

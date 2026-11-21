"""sshape2 helper: cut partial files out of recon/program/code/staticShape_p2.cpp by retail address markers (`// 0xADDR` comment lines).
usage: python3 -I recon/program/tools_sshape2/mkpart.py OUT.cpp "first-line comment" ADDR [ADDR ...] [+HELPER ...]
 each ADDR names the block that starts at the line `// 0xADDR` and runs to the next block start (`// 0x......`, `// (inline in retail` or `// retail's`);
 a HELPER (+substring of its first comment line, e.g. +ssResMan) block is copied in front. Blocks are written in the order given."""
import sys, re
ROOT = '/home/olli/claude/transfer/linux_kit/starsiege/'
lines = open(ROOT + 'recon/program/code/staticShape_p2.cpp').read().split('\n')
out, comment = sys.argv[1:3]
args = sys.argv[3:]
start = re.compile(r'^// (0x[0-9a-f]{6}|\(inline in retail|retail\'s)')
def block(first):
    j = first
    k = first + 1
    while k < len(lines) and not start.match(lines[k]):
        k += 1
    return lines[j:k]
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
        body += block(find('// 0x' + a))
text = '// ' + comment + '\n#include "staticShape_p.h"\n#include <string.h>\n#include <stdarg.h>\n#include <tString.h>\n#include <g_surfac.h>\n\n' + '\n'.join(body).rstrip() + '\n'
open(ROOT + out, 'w').write(text)
print(out, len(text))

"""mkpart.py NAME ADDR[,ADDR...] [--prelude-extra FILE]: writes recon/program/code/chatScheduler_NAME.cpp from the function blocks of
chatScheduler.cpp that start at the comment `// 0xADDR` (a block ends at the next top-level `// 0x` comment or section marker).
The prelude is everything before the first function block that is not a block (includes, externs, helper inlines); statics with
data (posScale/posInv) are replaced by externs. Helper of the chatsch run (2026-11-26); not a tool the project relies on."""
import re, sys
src = open('recon/program/code/chatScheduler.cpp').read()
name = sys.argv[1]; addrs = [a.lower() for a in sys.argv[2].split(',')]
extra = open(sys.argv[sys.argv.index('--prelude-extra') + 1]).read() if '--prelude-extra' in sys.argv else ''
lines = src.split('\n')
# block starts: lines matching ^// 0xADDR
first = next(i for i, l in enumerate(lines) if l.startswith('#include'))
starts = [i for i, l in enumerate(lines) if i > first and re.match(r'^// 0x[0-9a-f]{6}\b', l)]
def block(addr):
    for k, i in enumerate(starts):
        if lines[i].lower().startswith('// 0x' + addr[2:] if addr.startswith('0x') else '// 0x' + addr):
            j = starts[k + 1] if k + 1 < len(starts) else len(lines)
            # cut trailing section comments
            while j > i and (lines[j - 1].startswith('// ----') or lines[j - 1].strip() == '' or lines[j-1].startswith('static inline') ):
                j -= 1
            return '\n'.join(lines[i:j])
    sys.exit('no block ' + addr)
body = '\n\n'.join(block(a) for a in addrs)
pre = open('recon/program/tools_chatsch/prelude.txt').read()
hdr = '// Reconstruction (partial file %s of chatScheduler.cpp, retail 1.000): functions %s. See chatScheduler.cpp for the file bounds and the evidence.\n' % (name, ', '.join(addrs))
open('recon/program/code/chatScheduler_%s.cpp' % name, 'w').write(hdr + pre + extra + '\n' + body + '\n')
print('wrote chatScheduler_%s.cpp' % name)

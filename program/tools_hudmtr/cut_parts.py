"""Cut contiguous partial files from a draft .cpp whose functions are preceded by a `// 0xADDR ...` comment line.
usage: python3 -I cut_parts.py DRAFT NAME LO HI [LO HI ...]   -> writes recon/program/code/NAME.cpp holding the functions with LO <= addr < HI
The draft's text before the first `// 0x` comment (includes, namespace, shared structs) is the prelude of every part."""
import re, sys
draft, name = sys.argv[1], sys.argv[2]
rng = [(int(sys.argv[i], 16), int(sys.argv[i + 1], 16)) for i in range(3, len(sys.argv), 2)]
txt = open(draft).read()
tail = '}; // namespace SimGui'
body = txt[:txt.rindex(tail)]
blocks = re.split(r'(?m)^(?=// 0x[0-9a-f]+)', body)
prelude, funcs = blocks[0], blocks[1:]
out = []
for b in funcs:
    a = int(re.match(r'// (0x[0-9a-f]+)', b).group(1), 16)
    if any(lo <= a < hi for lo, hi in rng):
        out.append(b.rstrip('\n') + '\n\n')
head = '// Reconstruction (partial file of the HudMtrCtrl base-class file, retail 1.000 %s). Cut from recon/program/code/simGuiHudMtrCtrl.cpp (the work draft with the evidence).\n' % ', '.join('0x%x-0x%x' % r for r in rng)
prelude = prelude.split('\n', 4)[4] if prelude.startswith('//') else prelude
open('recon/program/code/%s.cpp' % name, 'w').write(head + prelude + ''.join(out) + tail + '\n')
print(name, len(out), 'functions')

"""Cut recon/program/code/simGuiHudBase.cpp (the work draft, functions marked by '// 0xADDR' comment lines) into partial files
simGuiHudBase_pN.cpp. usage: python3 -I cut.py   (the PARTS table below: name -> (retail range text, [function addresses]))"""
import re, os
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..'))
src = open(ROOT + '/recon/program/code/simGuiHudBase.cpp').read()
head_end = src.index('namespace SimGui')
includes = [l for l in src[:head_end].splitlines() if l.startswith('#include')]
body = src[head_end:]
body = body[body.index('{') + 1:body.rindex('}')]
blocks = {}
for m in re.finditer(r'^// (0x[0-9a-f]{6})[^\n]*\n(?:.*\n)*?\}\n', body, re.M):
    blocks[m.group(1)] = m.group(0)
PARTS = eval(open(os.path.dirname(os.path.abspath(__file__)) + '/parts.txt').read())
for name, (rng, addrs) in PARTS.items():
    out = ['// Reconstruction (partial file %s of the HudBaseCtrl / HudSimpleText file, Starsiege-only; retail 1.000 %s). Cut from recon/program/code/simGuiHudBase.cpp (the work draft with the bounds and the evidence). Names are GUESSES, see include/hudBase_p.h.' % (name, rng)]
    out += includes + ['', 'namespace SimGui', '{', '']
    for a in addrs:
        out.append(blocks['0x' + a])
    out.append('}')
    open(ROOT + '/recon/program/code/simGuiHudBase_%s.cpp' % name, 'w').write('\n'.join(out) + '\n')
    print(name, rng, len(addrs))

# cut the parts of simGuiMisBriefController.cpp (usage: python3 -I mkparts.py, from the repo root)
import re
src = open('recon/program/code/simGuiMisBriefController.cpp').read()
head_end = src.index('namespace SimGui')
head = src[:head_end]
body = src[head_end:]
# split function blocks at "// 0x..." comment lines
body = body.rstrip()
assert body.endswith('}')
body = body[:-1].rstrip() + '\n'
blocks = re.split(r'(?m)^(?=// 0x[0-9a-f]{6})', body)
pre = blocks[0]
funcs = {}
for b in blocks[1:]:
    addr = re.match(r'// (0x[0-9a-f]{6})', b).group(1)
    funcs[addr] = b.rstrip() + "\n"
parts = {
 1: ('0x4fceb8-0x4fd293', ['0x4fceb8','0x4fced0','0x4fcf18','0x4fcfa0','0x4fcfd4']),
 2: ('0x4fdc0c-0x4fdd6f', ['0x4fdc0c','0x4fdd10']),
 3: ('0x4fde78-0x4fe10b', ['0x4fde78','0x4fded8','0x4fdf68','0x4fe04c']),
}
for n,(rng,addrs) in parts.items():
    out = '// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiMisBriefController, part %d of simGuiMisBriefController.cpp: retail %s (cut by tools_misbriefcont/mkparts.py).\n' % (n, rng)
    out += '// Bounds, layout and names: simGuiMisBriefController.cpp, guiMisBriefController_p.h.\n'
    h = head[head.index('#include'):]
    if n > 1:
        h = ''.join(l for l in h.splitlines(True) if not re.search(r'simAction.h|grdBlock.h|grdFile.h', l))
    out += h
    out += 'namespace SimGui\n{\n\n'
    for a in addrs:
        b = funcs[a]
        out += b.rstrip() + '\n\n'
    out = out.rstrip()
    if out.endswith('}\n\n}') is False:
        pass
    out += '\n\n}\n'
    open('recon/program/code/simGuiMisBriefController_p%d.cpp' % n, 'w').write(out)

"""veh4: cut recon/program/code/vehicle_p1.cpp (the draft with every function) into the swapped parts vehicle_p1a..: each part = the header block of the draft
(everything before the first function comment) + the functions named. usage: python3 split_parts.py"""
import re, os
ROOT = '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/code/'
src = open(ROOT + 'vehicle_p1.cpp').read()
first = src.index('// 0x477cc0')
head = src[:first]
# blocks: start at each line "// 0xADDR" that begins a function comment
idx = [m.start() for m in re.finditer(r'^// 0x[0-9a-f]{6}[ ,]', src, re.M)]
idx.append(len(src))
blocks = {}
for a, b in zip(idx, idx[1:]):
    m = re.match(r'// 0x([0-9a-f]{6})', src[a:])
    blocks[m.group(1)] = src[a:b].rstrip() + '\n\n'
parts = {
 'a': ('478028', ['478028'], 'getAmmoMultiplier'),
 'b': ('4780c4', ['4780c4'], 'unmountComponent'),
 'c': ('47826c', ['47826c'], 'sub_47826c'),
 'd': ('47868c', ['47868c'], 'executeVehicleScript'),
 'e': ('4792fc', ['4792fc', '47936c', '479374', '4793c4', '4793e0', '479450', '479468', '47951c'], 'sub_4792fc .. getDisplayName'),
 'f': ('479640', ['479640', '479718', '4797c4', '4797e4'], 'sub_479640 .. sub_4797e4'),
 'g': ('479ed4', ['479ed4'], 'getUnk1fc'),
 'h': ('479ff0', ['479ff0'], 'removeIgnoredId'),
 'i': ('47a090', ['47a090'], 'clearAmmo'),
 'j': ('477cc0', ['477cc0'], 'sub_477cc0'),
 'k': ('479898', ['479898'], 'liveComponent'),
}
for k, (addr, keys, what) in parts.items():
    body = ''
    for key in keys:
        assert key in blocks, key
        body += blocks[key]
    hdr = '// Reconstruction (part %s of the Vehicle file A tail, Starsiege-only; retail 1.000 from 0x%s: %s; a copy of the functions of vehicle_p1.cpp, which holds the\n// file bounds, the evidence and the functions that are not exact; all names are GUESSES, see vehicle_p.h).\n' % (k, addr, what)
    rest = head.split('\n', 4)  # drop the first comment lines of the draft: keep from the first #include
    inc = head[head.index('#include'):]
    open(ROOT + 'vehicle_p1%s.cpp' % k, 'w').write(hdr + inc + body)
print('ok')

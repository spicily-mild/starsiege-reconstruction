"""C25 probe library (key C). Compile generated functions with the project flags, report per-variable R(register)/S(stack).
A variable is identified by v = h(ID): the instruction after 'call h' with eax=ID is 'mov REG, eax' (R) or a store (S).
usage in a sweep: res = build('name', {'f1': src, ...}) -> {fname: {ID: 'R:esi' | 'S'}}"""
import os, re, subprocess, hashlib
ROOT = '/home/olli/claude/transfer/linux_kit/starsiege'
WORK = ROOT + '/work/c25_C'
HDR = 'extern void g1(int); extern int h(int); extern int g2(int,int); extern void *mk(int); extern int cond(int);\n'
def build(name, funcs, hdr=HDR):
    src = hdr + '\n'.join(funcs.values())
    os.makedirs(WORK, exist_ok=True)
    p = WORK + '/' + name + '.cpp'
    open(p, 'w').write(src)
    r = subprocess.run([ROOT + '/tools/bcc32', '-5', '-O2', '-a4', '-f-', '-ff', '-k-', '-x-', '-pr', '-Jg', '-V', '-P', '-tWE', '-c', name + '.cpp'], cwd=WORK, capture_output=True, text=True)
    out = {}
    for fn in funcs:
        d = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/objdis.py', WORK + '/' + name + '.obj', '@' + fn + '$'], capture_output=True, text=True).stdout
        out[fn] = d
    return out, r.stdout
def classify(dis):
    L = [re.sub(r'^\s*[0-9a-f]+\s+', '', l).strip() for l in dis.splitlines()[1:]]
    res = {}
    for i, l in enumerate(L):
        m = re.match(r'mov eax, (0x[0-9a-f]+|\d+)$', l)
        if m and i + 2 < len(L) and re.match(r'call .*@h\$', L[i + 1]):
            nx = L[i + 2]
            m2 = re.match(r'mov (e[a-z]{2}), eax$', nx)
            res[int(m.group(1), 0)] = ('R:' + m2.group(1)) if m2 and m2.group(1) in ('ebx', 'esi', 'edi', 'ebp') else 'S'
    return res
def frame(dis):
    return dis.splitlines()[0] if dis else '?'

# raw-byte classifier (objdis misdecodes after a large jump table): b8 imm32, e8 rel32 (call h), then the store of eax
import sys
sys.path.insert(0, ROOT + '/scripts')
def funcbytes(name, fn):
    import calibrate as c
    pubs, segs, fix, names = c.parse_omf(WORK + '/' + name + '.obj')
    for si, sn in names.items():
        if sn != '_TEXT': continue
        lst = sorted((o, n) for n, (s, o) in pubs.items() if s == si)
        for k, (off, nm) in enumerate(lst):
            if nm.startswith('@' + fn + '$') or nm.startswith('@M@' + fn + '$'):
                end = lst[k + 1][0] if k + 1 < len(lst) else len(segs[si])
                return bytes(segs[si][off:end])
REG = {0xd8: 'ebx', 0xde if False else 0xf0: 'esi'}
def classify_raw(b):
    """map ID -> 'R:reg' or 'S' for v = h(ID) sites (mov eax,imm; call h; store eax). h's call is any e8; ID >= 100."""
    res = {}
    i = 0
    regs = {0xd8: 'ebx', 0xf0: 'esi', 0xf8: 'edi', 0xe8: 'ebp'}
    while i < len(b) - 12:
        if b[i] == 0xb8 and b[i + 5] == 0xe8:
            idv = int.from_bytes(b[i + 1:i + 5], 'little')
            if 100 <= idv < 100000:
                op, m = b[i + 10], b[i + 11]
                if op == 0x8b and m in regs: res[idv] = 'R:' + regs[m]
                elif op in (0x89, 0x8b) and m not in regs: res[idv] = 'S'
        i += 1
    return res

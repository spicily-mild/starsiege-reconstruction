# C25 weight probe runner (key W). usage as module: run(cases) -> string of R/S per case, in source order.
# case = (uses_source_string) ; variable is `int v = mk(K);` followed by the uses (v is live across the calls).
# Compiles a switch function with one case per entry, disassembles, reads the instruction after 'call mk' to decide register/stack.
import subprocess, re, os, sys
ROOT = '/home/olli/claude/transfer/linux_kit/starsiege'
WK = ROOT + '/work/c25_W'
HDR = "extern void g1(int); extern int mk(int); extern int h(int,int); extern int *mp(int); extern int cond(int); extern int N;\n"
def build(cases, name, pre='', decl='int v = mk(%d);'):
    s = HDR + pre + 'int __fastcall f(int t)\n{\n   switch (t)\n   {\n'
    for i, c in enumerate(cases):
        K = 10000 + 1000 * i
        s += '      case %d:\n      {\n         %s\n         %s\n         break;\n      }\n' % (K, (decl % (1000 + i) if '%d' in decl else decl), c)
    s += '   }\n   return 0;\n}\n'
    open('%s/%s.cpp' % (WK, name), 'w').write(s)
def compile_(name):
    for e in ('obj',):
        try: os.remove('%s/%s.obj' % (WK, name))
        except OSError: pass
    p = subprocess.run(['%s/tools/bcc32' % ROOT, '-5', '-O2', '-a4', '-f-', '-ff', '-k-', '-x-', '-pr', '-Jg', '-V', '-P', '-tWE', '-c', name + '.cpp'], cwd=WK, capture_output=True, text=True)
    err = [l for l in p.stdout.splitlines() if 'Error' in l]
    return err
def read(name, n):
    d = subprocess.run(['%s/.venv/bin/python' % ROOT, '-I', '%s/scripts/objdis.py' % ROOT, '%s/%s.obj' % (WK, name), '@f$qqri'], capture_output=True, text=True).stdout
    L = [re.sub(r'^\s*[0-9a-f]+\s+', '', l) for l in d.splitlines()]
    # the call to mk is shown as 'call 0x..' (+ junk 'add byte ptr [eax], al' lines when the fixup is decoded as bytes);
    # the instruction after the call (and junk) is 'mov REG, eax' (register) or 'mov [esp/ebp+x], eax' (stack).
    out = []; i = 0
    while i < len(L):
        if '@mk$' in L[i] or (L[i].startswith('call') and i+1 < len(L) and 'add byte ptr [eax], al' in L[i+1] and '@mk$' in ''.join(L[i+1:i+3])):
            j = i + 1
            while j < len(L) and L[j].startswith('add byte ptr [eax], al'): j += 1
            nx = L[j]
            m = re.match(r'mov (e\w\w), eax$', nx)
            out.append(m.group(1) if m else ('S' if re.match(r'mov dword ptr \[(esp|ebp)', nx) else '?'+nx))
            i = j
        else: i += 1
    return ''.join('S' if o == 'S' else ('R' if len(o) == 3 else '?') for o in out), out, d
def run(cases, name='p', **kw):
    build(cases, name, **kw)
    e = compile_(name)
    if e: return 'COMPILEFAIL ' + e[0]
    return read(name, len(cases))[0]
if __name__ == '__main__':
    print(run([sys.argv[1]] * int(sys.argv[2])))

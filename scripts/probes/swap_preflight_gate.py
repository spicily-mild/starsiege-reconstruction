#!/usr/bin/env python3
"""Gate for scripts/swap_preflight.py (2026-11-30): the four failed runs of the hudChat addLine swap of 2026-11-29 and 25 swapped files.

usage (repo root): python3 -I scripts/probes/swap_preflight_gate.py [G1 G2 G3 G4 G5 ...]      (default: all; about 2.5 minutes, G5 is most of it)
Known truth: G1-G3 are test parts cut here from the draft recon/program/code/simGuiHudChat.cpp at recon commit f899042 (written to
work/preflight_gate/<g>/code/, never to recon/; this script holds no recon text, only function names and the one stand-in declaration
of the lead's brief); G4 the --at form; G5 every 40th active line of tools/swaps.txt (25 lines of the passing relink), each run as if
it were new: all must PASS.
  G1  addLine alone at 0x524ef8                         -> FAIL: placement (`_DATA ... not a multiple of 4`, quirk O3) AND strict (registers only)
  G2  onPreRender + onRender + addLine at 0x524c48 6ded90 -> FAIL: owner simGuiHudIntDamage_p1.cpp, text and data
  G3  G1 with the call to SimGui::teamIndex(BYTE) put back -> FAIL: unresolved external SimGui::teamIndex(unsigned char) __fastcall
  G4  --at 0x524c48                                     -> the simGuiHudIntDamage_p1 line
  G5  25 swapped lines                                  -> 25 PASS
Prints one line per case, each false FAIL of G5 with its reasons, the run times, and a SCORE line (it goes in swap_preflight.py's docstring)."""
import os, re, subprocess, sys, time
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, ROOT + '/scripts')
import swap_preflight as sp
TOOL = [sys.executable, '-I', ROOT + '/scripts/swap_preflight.py']
GATE = ROOT + '/work/preflight_gate'
DRAFT = ('f899042', 'program/code/simGuiHudChat.cpp')

def run(args):
    t = time.time(); p = subprocess.run(TOOL + args, capture_output=True, text=True, cwd=ROOT)
    return p.stdout + p.stderr, time.time() - t

def part(name, funcs, edit=None, first=True):
    """Header of the draft + the named member functions (+ the one-line helpers between functions) + the namespace's close.
    first=False: a part that is not the file's first, as the lead cut it on 2026-11-29: without the file's first data item (the static
    float at 0x6ded90) and the three headers whose literals follow it (".sae" ".dtb" ".dtf"), so its _DATA is its own literals only."""
    src = subprocess.run(['git', '-C', ROOT + '/recon', 'show', '%s:%s' % DRAFT], capture_output=True, text=True, check=True).stdout.splitlines()
    starts = [k for k, l in enumerate(src) if re.match(r'^(?:\S.*[\s*&])?HudMtr\w+::~?\w+\(.*\)\s*$', l) and not l.startswith('//')]
    head = src[:starts[0]]
    while head and (head[-1].startswith('//') or not head[-1].strip()): head.pop()
    if not first: head = [l for l in head if not re.match(r'#include "(simAction|grdBlock|grdFile)\.h"|static float ', l)]
    body = []; loose = []
    for n, k in enumerate(starts):
        e = next(j for j in range(k, len(src)) if src[j] == '}')
        if any(re.search(r'::%s\(' % f, src[k]) for f in funcs): body += loose + src[k:e + 1] + ['']
        nxt = starts[n + 1] if n + 1 < len(starts) else len(src)
        loose = [l for l in src[e + 1:nxt] if l.startswith('static inline')]       # helpers such as the PlayerManager lookup before addLine
    txt = '\n'.join(head + [''] + body + ['};', ''])
    if edit: txt = edit(txt)
    d = '%s/%s/code' % (GATE, name); os.makedirs(d, exist_ok=True)
    p = '%s/simGuiHudChat_%s.cpp' % (d, name); open(p, 'w').write(txt)
    return p

def g3_edit(t):
    assert 'sub_4194c4(team)' in t and 'namespace SimGui\n{\n' in t
    return t.replace('sub_4194c4(team)', 'teamIndex(team)').replace('namespace SimGui\n{\n', 'namespace SimGui\n{\nextern int teamIndex(BYTE team);\n', 1)

def main(argv):
    want = set(argv) or {'G1', 'G2', 'G3', 'G4', 'G5'}; ok = {}; times = []
    def case(g, label, args, tests):
        out, dt = run(args); first = out.splitlines()[0] if out.strip() else '(no output)'
        miss = [name for name, rx in tests if not re.search(rx, out)]
        ok[g] = not miss
        print('%s %-4s %s  (%.1f s)\n     %s' % (g, 'met' if not miss else 'MISS', label, dt, first))
        for l in out.splitlines()[1:]:
            if l.startswith('  reason:'): print('     ' + l.strip()[:230])
        if miss: print('     not found in the output: %s' % ', '.join(miss)); print('\n'.join('     | ' + l[:200] for l in out.splitlines()[:40]))
    if 'G1' in want:
        case('G1', 'addLine alone at 0x524ef8', [part('g1', ['addLine'], first=False), '524ef8'],
             [('FAIL', r'^PREFLIGHT FAIL'), ('placement O3', r'reason: placement: .*not a multiple of 4'), ('registers only', r'REGISTERS ONLY')])
    if 'G2' in want:
        case('G2', 'onPreRender + onRender + addLine at 0x524c48 6ded90', [part('g2', ['onPreRender', 'onRender', 'addLine']), '524c48', '6ded90'],
             [('FAIL', r'^PREFLIGHT FAIL'), ('owner text+data', r'reason: owner: recon/program/code/simGuiHudIntDamage_p1\.cpp .*(text .*data|data .*text)')])
    if 'G3' in want:
        case('G3', 'addLine calling SimGui::teamIndex(BYTE) at 0x524ef8', [part('g3', ['addLine'], g3_edit, first=False), '524ef8'],
             [('FAIL', r'^PREFLIGHT FAIL'), ('unresolved', r'reason: unresolved external SimGui::teamIndex\(unsigned char\) __fastcall')])
    if 'G4' in want:
        case('G4', '--at 0x524c48', ['--at', '0x524c48'], [('line', r'recon/program/code/simGuiHudIntDamage_p1\.cpp 524c48 6ded90')])
    if 'G5' in want:
        lines = sp.swaps_lines()[::40][:25]; npass = 0; false = []; tot = [0] * 6; nasm = 0
        for no, line, src, t, pl in lines:
            out, dt = run(line.split()); times.append(dt); first = out.splitlines()[0] if out.strip() else '(no output)'
            nasm += src.endswith('.asm')
            m1 = re.search(r'^1 strict  (\d+) of (\d+) functions exact at \S+ \((\d+) B', out, re.M); m4 = re.search(r'^4 extern  (\d+) externals .*?\((\d+) inside other swapped files, (\d+) in library', out, re.M)
            for k, v in enumerate((m1.group(2), m1.group(3)) if m1 else ()): tot[k] += int(v)
            for k, v in enumerate(m4.groups() if m4 else ()): tot[2 + k] += int(v)
            if first.startswith('PREFLIGHT PASS'): npass += 1
            else: false.append((no, line, [l.strip() for l in out.splitlines() if l.startswith('  reason:')] or out.splitlines()[-3:]))
        ok['G5'] = npass == len(lines)
        print('G5 %-4s %d of %d swapped lines PASS (every 40th active line of %s)' % ('met' if ok['G5'] else 'MISS', npass, len(lines), sp.rel(sp.SWAPS)))
        for no, line, why in false:
            print('     false FAIL line %d: %s' % (no, line))
            for w in why: print('        ' + w[:230])
        print('     compared in these runs: %d functions, %d B of _TEXT; %d externals, of them %d inside other swapped files and %d in library code '
              '(names agree); %d of the lines are .asm (object of work/m4, not compiled here)' % (tuple(tot[:5]) + (nasm,)))
        ts = sorted(times)
        print('     one run: median %.1f s, %.1f s to %.1f s (%d runs, compile included)' % (ts[len(ts) // 2], ts[0], ts[-1], len(ts)))
    print('SCORE: %s' % ', '.join('%s %s' % (g, 'met' if v else 'MISS') for g, v in sorted(ok.items())))
    return 0 if all(ok.values()) else 1

if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))

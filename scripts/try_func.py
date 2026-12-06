"""One-command loop for cheap agents: compile SRC with the project flags and compare ONE function with retail.
usage: .venv/bin/python -I scripts/try_func.py SRC SYMBOL-SUBSTRING RETAIL_ADDR [RETAIL_SIZE] [-s|-S]
First line is the verdict: COMPILE-ERROR (first errors follow), NO-SYMBOL (the symbols the object has follow), SAME-SHAPE (identical
after normalising addresses: call/data targets are NOT checked here; the relink checks them later) or DIFF <similarity> (first hunks follow,
capped at 40 lines).
2026-12-06 (try_func.py, funcdiff.py): SAME-SHAPE only when the bytes are equal too (fixup bytes masked). Every instruction paired but the
bytes differ (a jump short in retail, near here...): `SAME-INSTRUCTIONS` + the line naming the offsets, exit 4 (GuiPhoneList removeEntry 0x4e6cf4: 208 B
against 200 B, 2 near jumps at +0x1e +0x2e). Scripts that read the old verdict words and must learn the new one: see the report. `| head` ends quietly. The object goes to work/twins/obj/, or to $SS_WORK/tf/ when SS_WORK is set (2026-12-03: one folder per agent; in the
shared folder the objects of many agents collided, also by case). SRC must live in a folder named `code` (Dynamix built from the library folder).
With -s or -S the compare is LENIENT (funcdiff: -s ignores stack slots, -S also which register is used), so a match there is never
SAME-SHAPE: the verdict is SLOTS-ONLY or REGISTERS-ONLY with the strict figure (exit 3: record `functional`, do not swap), and a DIFF
line gives both figures. Judge a round of spellings with the strict form (no flag). Why (2026-11-29): hudChat addLine 0x524ef8 printed
SAME-SHAPE 100% under -S, was taken for exact and cost four failed checks. Gate (2026-11-30, the draft simGuiHudChat.cpp): addLine prints
DIFF 94.8% without a flag and REGISTERS-ONLY (strict 94.8%) with -S; onPreRender 0x524c48 prints SAME-SHAPE with and without -S.
2026-12-06: under a DIFF the quirks whose trigger fires on the diff are named (scripts/quirk_triggers.py --diff; at most four, each with its "try:" line)."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0, ROOT + '/scripts')
import calibrate as c
import signal; signal.signal(signal.SIGPIPE, signal.SIG_DFL)   # 2026-12-06: `| head` ends quietly
a = [x for x in sys.argv[1:] if not x.startswith('-')]; fl = [x for x in sys.argv[1:] if x in ('-s', '-S')]
if len(a) < 3: sys.exit(__doc__)
src, sym, addr = os.path.abspath(a[0]), a[1], a[2]
OUT = os.path.join(ROOT, os.environ['SS_WORK'].rstrip('/'), 'tf') if os.environ.get('SS_WORK') else ROOT + '/work/twins/obj'
os.makedirs(OUT, exist_ok=True)
obj = c.compile_at(src, OUT, c.SETS['base'] if hasattr(c, 'SETS') else c.BASE)
if not obj:
    log = open(OUT + '/%s.log' % os.path.basename(src).rsplit('.', 1)[0], errors='replace').read()
    print('COMPILE-ERROR'); print('\n'.join([l for l in log.splitlines() if re.search(r'Error|Warning W8', l)][:8])); sys.exit(1)
def fd(flags):
    p = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/funcdiff.py', obj, sym, addr] + a[3:4] + flags + ['-C', '1'],
                       capture_output=True, text=True, errors='replace')
    return (p.stdout + p.stderr).strip().splitlines()
def same(o): return any('identical after normalisation' in l for l in o)
def bytesdiff(o): return [l for l in o if l.startswith('same instructions, bytes differ')]
def sim(o): m = re.search(r'similarity ([\d.]+)%', o[0] if o else ''); return m.group(1) if m else '?'
out = fd(fl)
if not out or 'no symbol' in ' '.join(out[:2]).lower() or 'not found' in ' '.join(out[:2]).lower():
    print('NO-SYMBOL'); print('\n'.join(out[:3]))
    ls = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/objdis.py', obj, '--head', '0'], capture_output=True, text=True).stdout
    print('symbols in the object:\n' + '\n'.join('  ' + l.split()[3] for l in ls.splitlines() if len(l.split()) > 3)[:1500]); sys.exit(1)
strict = fd([]) if fl else out             # the strict compare decides; a flag only says what kind of difference is left
if same(strict): print('SAME-SHAPE  ' + strict[0]); sys.exit(0)
if bytesdiff(strict):                      # 2026-12-06: every instruction pairs, the bytes do not (jump encodings...): not SAME-SHAPE, exit 4
    print('SAME-INSTRUCTIONS  ' + strict[0]); print(bytesdiff(strict)[0]); sys.exit(4)
if same(out):                              # only with -s / -S
    print('%s (%s match; strict %s%%: NOT exact, record `functional`, do not swap)  %s' % (
        'REGISTERS-ONLY' if '-S' in fl else 'SLOTS-ONLY', fl[-1], sim(strict), out[0])); sys.exit(3)
print('DIFF %s%%' % sim(out) + (' under %s (lenient); strict %s%%' % (fl[-1], sim(strict)) if fl else '')); print('\n'.join(out[:40]))
try:                                       # 2026-12-06: the quirk rows whose trigger fires on this diff (scripts/quirk_triggers.py; none is fine)
    q = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/quirk_triggers.py', '--diff', obj, sym, addr] + a[3:4], capture_output=True, text=True, errors='replace', timeout=60).stdout
    q = [l for l in q.splitlines() if re.match(r'C\d+ \[|    try:', l)]
    if q: print('quirks that may apply (docs/BORLAND_QUIRKS.md; a hint, not a verdict):\n' + '\n'.join(q[:8]))
except Exception: pass
sys.exit(2)

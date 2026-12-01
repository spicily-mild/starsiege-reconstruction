#!/usr/bin/env python3
"""Queue labels checked by vtable stores: an unstarted function that stores class X's vtable address while its label says Y (W-063, 144th).
Why: the class labels of tables/match_status.csv (`class:X`, split_gaps.py) come from names and vtable SLOTS, then runs between them; a
constructor or destructor is in no slot, so it takes its neighbours' label (0x4bdadc, the ctor of FGIRCActiveTextEdit, was labelled
"TaggedClass<ESPalette>"; a wave item was drawn from that). A ctor/dtor writes its own class's vtable pointer: `mov dword [reg(+disp8)], imm32`
(C7 /0) with imm32 = a vtable address of tables/rtti_classes_retail.csv. The class of the LAST such store at displacement 0 is the most
derived one (a ctor stores the base vtables first; a dtor stores its own first, so dtors are scored apart).
Gate (144th, 2026-12-01; truth = matching functions named X::X / X::~X): ctors 85 right, 7 wrong (all construct a member object after
themselves: SimTerrain -> SimXYDB, SimWorld -> SimLightSet, Canvas -> SimGui::Event ...), 31 no store; dtors 40 right of 40, 45 no store.
Round 2 (the last): the most derived store decides; inline `new XEvent` in a method and member sub-objects (X::RenderImage) are dropped.
Run (same day): 91 unstarted functions, 15,564 B, whose store names no class of their label. The main pattern: a file's CONSTRUCTOR carries
the previous file's label, so queue ranges start one function late (0x4eddb0 GuiVehicleView ctor labelled GuiShapeView; 0x4e1454 GuiListLabel
ctor labelled GuiPaletteCtrl; 0x4bdadc GuiActiveTextEdit labelled TaggedClass<ESPalette>; the SimGui ctors 0x4d63f4..0x530b24, about 45 rows);
24 `Persistent::TaggedClass<X>` create() rows are labelled with the class one before the one they construct (PlayerManager's event list
0x4242d0..0x4253dc). wave_items.py uses last_store() for its facts (W-063).
usage (repo root): python3 -I scripts/probes/vtable_store_labels.py [--gate] [--all]
  --gate: score on matching functions named X::X / X::~X (truth: the name).  default: unstarted functions whose store disagrees with the label.
"""
import csv, os, re, struct, sys, collections
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(ROOT)
exe = open('data/builds/Starsiege_1000_retail.exe', 'rb').read()
pe = struct.unpack_from('<I', exe, 0x3c)[0]; nsec = struct.unpack_from('<H', exe, pe + 6)[0]; opt = struct.unpack_from('<H', exe, pe + 20)[0]
base = struct.unpack_from('<I', exe, pe + 52)[0]; secs = []
for i in range(nsec):
    o = pe + 24 + opt + 40 * i; vs, va, rs, ro = struct.unpack_from('<IIII', exe, o + 8); secs.append((base + va, max(vs, rs), ro))
def rd(a, n):
    for va, sz, ro in secs:
        if va <= a < va + sz: return exe[ro + a - va: ro + a - va + n]
    return b''
vt = {}
for r in csv.DictReader(open('tables/rtti_classes_retail.csv', newline='', encoding='utf-8', errors='replace')):
    for m in re.finditer(r'0x([0-9a-f]+)\(', r['vtables']): vt[int(m.group(1), 16)] = r['name']
def stores(a, n):
    b = rd(a, n); out = []
    for i in range(len(b) - 5):
        if b[i] != 0xc7: continue
        modrm = b[i + 1]; mod, reg, rm = modrm >> 6, (modrm >> 3) & 7, modrm & 7
        if reg != 0 or rm == 4 or mod == 3: continue                 # C7 /0, no SIB, memory operand
        if mod == 0 and rm != 5: disp, l = 0, 2
        elif mod == 1: disp, l = struct.unpack_from('<b', b, i + 2)[0], 3
        else: continue
        if i + l + 4 > len(b): continue
        imm = struct.unpack_from('<I', b, i + l)[0]
        if imm in vt: out.append((disp, vt[imm]))
    return out
def short(c): return re.sub(r'^.*::', '', re.sub(r'<.*>', '', c))
def last_store(a, n):
    """The class of the last vtable store at +0 in the function a..a+n, or None (wave_items.py uses it)."""
    s = [c for d, c in stores(a, n) if d == 0]
    return s[-1] if s else None

if __name__ == '__main__':
    rows = list(csv.DictReader(open('tables/match_status.csv', newline='', encoding='utf-8', errors='replace')))
    if '--gate' in sys.argv:
        sc = collections.Counter(); bad = []
        for r in rows:
            m = re.match(r'(.*)::(~?)(\w+)$', r['name'] or '')
            if not m or r['status'] != 'matching' or short(m.group(1)) != m.group(3): continue
            s = [c for d, c in stores(int(r['addr'], 16), int(r['size'])) if d == 0]
            kind = 'dtor' if m.group(2) else 'ctor'
            if not s: sc[kind, 'no store'] += 1; continue
            pick = s[0] if kind == 'dtor' else s[-1]
            ok = pick == m.group(1) or pick.endswith('::' + m.group(1)) or m.group(1).endswith('::' + pick) or short(pick) == short(m.group(1))
            sc[kind, 'right' if ok else 'WRONG'] += 1
            if not ok and len(bad) < 8: bad.append('%s %s -> %s' % (r['addr'], r['name'], pick))
        for k in sorted(sc): print('%-5s %-9s %d' % (k[0], k[1], sc[k]))
        print('\n'.join(bad)); sys.exit()
    n = 0; tot = 0
    for r in rows:
        if r['status'] != 'unstarted' or not r['tu'].startswith('class:'): continue
        s = [c for d, c in stores(int(r['addr'], 16), int(r['size'])) if d == 0]
        if not s: continue
        lab = r['tu'][6:]; labs = [short(x) for x in re.sub(r' \[.*\]$', '', lab).split('+')]
        if any(short(c) in labs for c in s) and '--all' not in sys.argv: continue
        if '--all' not in sys.argv:                     # round 2: inline `new XEvent(...)` in a method, and member sub-objects (X::RenderImage)
            if s[-1].endswith('Event') and not any('Event' in x for x in labs): continue
            if '::' in s[-1] and short(s[-1].rsplit('::', 1)[0]) in labs: continue
        n += 1; tot += int(r['size'])
        print('%s %5s B  label %-40s stores vtable of: %s' % (r['addr'], r['size'], lab[:40], ' > '.join(dict.fromkeys(s))))
    print('unstarted functions with a vtable store at +0 that names no class of their label: %d (%d B)' % (n, tot))
    print('left out: functions with no C7 /0 store at +0 (a vtable set through a register, or none), labels that are not class:')

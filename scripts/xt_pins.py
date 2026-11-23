#!/usr/bin/env python3
"""Type-descriptor pins from the RTTI table: for every Borland type descriptor `@$xt$<len><name>` an OMF object defines as a communal,
print the tools/communal_pins.txt line with its retail address, the RTTI tpid of that class (tables/rtti_classes_retail.csv).

Why (WORK_PACKAGES §4a "type-descriptor pins from the RTTI table", multiplier): find_pins.py locates communals by their bytes, so a
descriptor whose bytes differ (fixups, a light class) gets no hit; a swapped part that dynamic_casts then lays the descriptor out itself,
the relink grows (BSS -376 B for SimCameraOrbit p7, 2026-11-23). The tpid IS the descriptor's address.

usage (repo root): python3 -I scripts/xt_pins.py OBJ... [--apply "comment"]   print pin lines for the descriptors the objects define
                   python3 -I scripts/xt_pins.py --score                      gate: every hand-made @$xt$ pin in tools/communal_pins.txt
Rows: PIN (new line), HAVE (already pinned, same address), CLASH (pinned at another address), NORTTI (no class of that name in the
retail RTTI table: a template or a class without RTTI; find_pins.py by bytes instead). --apply appends the PIN lines under the comment.
A pin is right only when retail's descriptor lies in a delinked block, not in a swapped file (then it is the drop case of delink_retail.py):
the relink decides; check_state --full after an --apply.
Score (2026-11-23): 12 of 12 hand-made @$xt$ pins in communal_pins.txt reproduced (name -> tpid), 0 differ; every descriptor of
simCameraOrbit.obj (31, templates included) maps. Use measured once: the 9 pins of simCameraOrbit_p7 did NOT fix its failing relink
(BSS -376 at 0x71d394 before and after; with the pins .text also shrank by 0x600): the address is right, whether pinning helps is the relink's word."""
import csv, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
import omf
from omf_communal import _comdef_entries

PINS = ROOT + '/tools/communal_pins.txt'
XT = re.compile(r'^@\$xt\$(\d+)(.+)$')

def rtti():
    return {r['name']: int(r['tpid'], 16) for r in csv.DictReader(open(ROOT + '/tables/rtti_classes_retail.csv'))}

BUILTIN = {'v': 'void', 'c': 'char', 'i': 'int', 'l': 'long', 's': 'short', 'f': 'float', 'd': 'double', 'ui': 'unsigned int',
           'uc': 'unsigned char', 'zc': 'signed char', 'us': 'unsigned short', 'ul': 'unsigned long', 'o': 'bool'}

def _qual(s):
    """a Borland qualified name with template parts: 'Persistent@%TaggedClass$t19SimCameraOrbitEvent%' -> C++ spelling, or None"""
    out = ''; k = 0
    while k < len(s):
        if s[k] == '%':
            j = s.index('$', k); out += s[k + 1:j]; k = j + 1; args = []
            while s[k] != '%':
                if s[k] != 't': return None
                k += 1; ptr = ''
                while s[k] in 'px':
                    ptr = (' *' if s[k] == 'p' else ' const') + ptr; k += 1
                m = re.match(r'\d+', s[k:])
                if m:
                    n = int(m.group()); k += len(m.group()); a = _qual(s[k:k + n]); k += n
                    if a is None: return None
                else:
                    b = next((b for b in sorted(BUILTIN, key=len, reverse=True) if s.startswith(b, k)), None)
                    if b is None: return None
                    a = BUILTIN[b]; k += len(b)
                args.append(a + ptr)
            out += '<' + ', '.join(args) + '>'; k += 1
        elif s[k] == '@':
            out += '::'; k += 1
        else:
            out += s[k]; k += 1
    return out

def class_of(sym):
    m = XT.match(sym)
    if not m or int(m.group(1)) != len(m.group(2)):
        return None
    try:
        return _qual(m.group(2))
    except (ValueError, IndexError):
        return None

def pinned():
    out = {}
    for l in open(PINS):
        p = l.split()
        if len(p) >= 2 and not l.startswith('#'):
            out[p[0]] = int(p[1], 16)
    return out

def descriptors(path):
    d = open(path, 'rb').read(); names = []
    for t, body, _ in omf.records(d):
        if t == 0xB0:
            names += [n for n, _, _ in _comdef_entries(body) if n.startswith('@$xt$')]
    return names

def main(a):
    tab, have = rtti(), pinned()
    if '--score' in a:
        ok = bad = 0
        for sym, addr in have.items():
            c = class_of(sym)
            if c is None: continue
            got = tab.get(c)
            if got == addr: ok += 1
            else: bad += 1; print('DIFFER', sym, hex(addr), 'rtti', got and hex(got))
        print(f'score: {ok} reproduced, {bad} differ'); return
    comment = None
    if '--apply' in a:
        i = a.index('--apply'); comment = a[i + 1]; del a[i:i + 2]
    new = []
    for obj in a:
        for sym in sorted(set(descriptors(obj))):
            c = class_of(sym); t = tab.get(c) if c else None
            if sym in have:
                print(('HAVE  ' if have[sym] == t or t is None else 'CLASH '), sym, hex(have[sym]), os.path.basename(obj))
            elif t is None:
                print('NORTTI', sym, os.path.basename(obj))
            else:
                print('PIN   ', sym, hex(t)[2:], os.path.basename(obj)); new.append(f'{sym} {hex(t)[2:]}')
    new = sorted(set(new))
    if comment and new:
        with open(PINS, 'a') as f:
            f.write(f'# {comment}\n' + ''.join(l + '\n' for l in new))
        print(f'appended {len(new)} pin lines')

if __name__ == '__main__':
    main(sys.argv[1:])

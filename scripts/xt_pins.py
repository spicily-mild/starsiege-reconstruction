"""Type-descriptor pins straight from the RTTI table (WORK_PACKAGES §4a, multiplier, 2026-11-22 item; written 2026-11-25).

find_pins.py locates a communal by its bytes, so a type descriptor `@$xt$<len><name>` whose bytes differ from retail (fixups, a light
class) gives 0 hits. Its retail address is the RTTI type id (`tpid` of tables/rtti_classes_retail.csv). This prints the
tools/communal_pins.txt line for every `@$xt$` communal an object defines, with the length prefix computed, and says which are
already pinned (and whether the pinned address agrees).

usage: .venv/bin/python -I scripts/xt_pins.py OBJ [OBJ...]     print the pin lines for the type descriptors these objects define
       python3 -I scripts/xt_pins.py --gate             score the name -> tpid mapping against every @$xt$ pin in communal_pins.txt
Plain and namespaced class names (`A@B`) and templates with class arguments (`A@%Name$t13Hud@HudLayout%` -> `A::Name<Hud::HudLayout>`,
the RTTI spelling) are mapped; a template with a builtin argument, or a name not in the RTTI table, is printed as UNMAPPED: find those
with find_pins.py or by hand. A pin line is a hint until the relink passes with it.

Gate (2026-11-25, round 2): 16 of 16 @$xt$ pins of communal_pins.txt (14 active incl. the template TaggedClass<Hud::HudLayout>, 2
commented) map to the pinned address, 0 differ, 0 unmapped. Round 1 (no templates): 15 agree, 1 unmapped.
Coverage (795 relink objects of work/m4): 4345 of 5245 @$xt$ communals map (83%); the 900 left are templates over pointer or builtin
types (`%Vector$tpv%` = RTTI `Vector<void *>`, `$ti` int, `$tc` char, `$tui`) and arrays (`@$xt$a2$...`). Stop rule reached (two rounds):
mapping `tp<len>name` -> `name *` and the builtin letters is the next step if someone needs them. Run with .venv/bin/python (capstone)."""
import csv, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
PINS = ROOT + '/tools/communal_pins.txt'
tp = {r['name']: int(r['tpid'], 16) for r in csv.DictReader(open(ROOT + '/tables/rtti_classes_retail.csv'))}

def demangle(m):
    """'@$xt$19SimGui@GuiFancyList' -> 'SimGui::GuiFancyList'; None for a template or a bad length."""
    g = re.fullmatch(r'@\$xt\$(\d+)(.+)', m)
    if not g or int(g.group(1)) != len(g.group(2)): return None
    s = g.group(2)
    t = re.fullmatch(r'(.*?)%([A-Za-z_]\w*)\$(.+)%', s)          # Borland template: Space@%Name$t<len><arg>[t<len><arg>...]%
    if not t: return None if '%' in s else s.replace('@', '::')
    args, rest = [], t.group(3)
    while rest:
        a = re.match(r't(\d+)', rest)                                 # class arguments only; a builtin argument ($i, ...) -> None
        if not a: return None
        n = int(a.group(1)); args.append(rest[a.end():a.end() + n].replace('@', '::')); rest = rest[a.end() + n:]
    return (t.group(1) + t.group(2)).replace('@', '::') + '<' + ','.join(args) + '>'

def mangle(cls):
    s = cls.replace('::', '@'); return '@$xt$%d%s' % (len(s), s)

def pinned():
    out = {}
    for l in open(PINS):
        t = l.lstrip('# ').split()
        if len(t) >= 2 and t[0].startswith('@$xt$'):
            try: out[t[0]] = (int(t[1], 16), l.startswith('#'))
            except ValueError: pass
    return out

def gate():
    ok = bad = unm = 0
    for m, (a, com) in sorted(pinned().items()):
        c = demangle(m)
        if c is None or c not in tp: unm += 1; print('UNMAPPED %-50s pinned %x%s' % (m, a, ' (commented)' if com else '')); continue
        if tp[c] == a: ok += 1
        else: bad += 1; print('DIFFERS  %-50s pinned %x, RTTI tpid %x' % (m, a, tp[c]))
    print('gate: %d agree, %d differ, %d unmapped (templates or names not in the RTTI table)' % (ok, bad, unm))

def objs(paths):
    import obj_externs
    pins = pinned()
    for p in paths:
        obj_externs.layout(p)
        xs = sorted(n for n in obj_externs.layout.communals if n.startswith('@$xt$'))
        print('== %s: %d type descriptors' % (p, len(xs)))
        for m in xs:
            c = demangle(m)
            if c is None or c not in tp: print('  UNMAPPED %s' % m); continue
            line = '%s %x' % (m, tp[c])
            if m in pins:
                a, com = pins[m]
                print('  %-60s %s' % (line, 'pinned' + (' (commented out)' if com else '') + ('' if a == tp[c] else ' AT %x: DIFFERS' % a)))
            else: print('  %-60s new' % line)

if __name__ == '__main__':
    a = sys.argv[1:]
    if not a: sys.exit(__doc__)
    gate() if a == ['--gate'] else objs(a)

"""Which fixups make a symbol resolve to several retail addresses (probe of 2026-11-27, 88th)? When delink_retail.py stops with "externals resolve to no or several retail addresses", say WHICH
fixups give each ambiguous symbol its addresses (segment or communal of the object, offset in it, retail site, target).
A symbol that resolves to two addresses usually means one communal of the object was placed at the wrong retail spot: its fixups
then read whatever retail holds there. The segment whose fixups disagree with the others is the misplaced one.

usage (repo root): .venv/bin/python -I scripts/probes/multi_resolve.py OBJ _TEXT=ADDR [_DATA=ADDR]
Runs delink_retail.py's preparation of that one object (--swap OBJ ... --no-link) with obj_externs.resolve wrapped, and on the
failure re-resolves the last placement with source tracking.
Gate (2026-11-27): persistent.obj, eight ambiguous symbols; the probe named the five misplaced inline dtors, whose fix (implicit
dtors) the relink then confirmed: one remaining symbol (Scramble's vtable, a missing slot), again confirmed by the fix. Two rounds used."""
import os, sys, runpy, struct, collections
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, ROOT + '/scripts'); os.chdir(ROOT)
import obj_externs, omf
orig = obj_externs.resolve; last = {}
def wrapped(obj, placement, pe=None):
    last['a'] = (obj, dict(placement), pe); return orig(obj, placement, pe)
obj_externs.resolve = wrapped

def tracked(obj, placement, pe):
    """obj_externs.resolve, but each found target carries the (segment, offset, site) it came from."""
    d = open(obj, 'rb').read()
    lnames = ['']; segs = ['']; exts = ['']; cur = None; virt = ['']; led = b''
    segname = lambda i: virt[i - 0x4000] if i >= 0x4000 else segs[i]
    tthreads = {}; src = collections.defaultdict(list)
    def rd32(va):
        for s in pe.secs:
            if s[1] <= va < s[1] + s[4]: return struct.unpack_from('<I', pe.d, s[3] + va - s[1])[0]
    for r in omf.records(d):
        t, b = r[0], r[1]
        if t == 0x96: lnames += obj_externs._names(b)
        elif t in (0x98, 0x99):
            k = 1 + (2 if t == 0x98 else 4); ni = b[k] if b[k] < 128 else ((b[k] & 0x7f) << 8 | b[k + 1]); segs.append(lnames[ni])
        elif t == 0x8C:
            k = 0
            while k < len(b): n = b[k]; exts.append(b[k + 1:k + 1 + n].decode('latin-1')); k += 1 + n; k += 1 if b[k] < 128 else 2
        elif t == 0xB0:
            for nm, dt, L in obj_externs._comdefs(b): virt.append(nm); exts.append(nm)
        elif t in (0xA0, 0xA1):
            si, k = obj_externs._idx(b, 0); off = struct.unpack_from('<I' if t == 0xA1 else '<H', b, k)[0]; cur = (segname(si), off); led = b[k + (4 if t == 0xA1 else 2):]
        elif t in (0x9C, 0x9D):
            for kind, v in omf.fixupp_items(b, t == 0x9D):
                if kind == 'thread':
                    b0 = v[0]
                    if not (b0 >> 6) & 1:
                        meth = (b0 >> 2) & 3; idx = v[1] if len(v) > 1 else 0
                        if len(v) > 2 and v[1] & 0x80: idx = ((v[1] & 0x7f) << 8) | v[2]
                        tthreads[b0 & 3] = (meth, idx)
                    continue
                m, lt, dofs, fd, frame_d, targ_d, disp = v
                if cur is None or cur[0] not in placement: continue
                if fd & 0x08: tm, td = tthreads[fd & 3]
                else: tm, td = fd & 3, targ_d
                site = placement[cur[0]] + cur[1] + dofs; val = rd32(site)
                if val is None: continue
                inpl = struct.unpack_from('<I', led, dofs)[0] if dofs + 4 <= len(led) and lt in (9, 13) else 0
                tgt = (site + 4 + val - inpl) & 0xffffffff if m == 0 else (val - (disp or 0) - inpl) & 0xffffffff
                name = exts[td] if tm == 2 else segname(td) if tm == 0 and segname(td) not in placement else None
                if name: src[name].append((cur[0], cur[1] + dofs, site, tgt))
    return src

try:
    sys.argv = ['delink_retail.py', '--swap'] + sys.argv[1:] + ['--no-link']
    runpy.run_path(ROOT + '/scripts/delink_retail.py', run_name='__main__')
    print('no failure')
except SystemExit as e:
    if e.code in (0, None): print('no failure (delink_retail.py prepared the object)'); sys.exit(0)
    print(str(e)[:300])
    if 'a' not in last: raise
    obj, pl, pe = last['a']; src = tracked(obj, pl, pe)
    print('placement:', ', '.join('%s=%#x' % (k, v) for k, v in sorted(pl.items(), key=lambda x: x[1])))
    for n, L in sorted(src.items()):
        if len({x[3] for x in L}) < 2: continue
        print('\n%s -> %s' % (n, ' '.join(sorted({hex(x[3]) for x in L}))))
        by = collections.defaultdict(list)
        for sg, o, site, tgt in L: by[(sg, tgt)].append((o, site))
        for (sg, tgt), v in sorted(by.items(), key=lambda x: x[0][1]):
            print('   %#x  from %-50s %d fixup(s), first at +%#x (retail %#x)' % (tgt, sg[:50], len(v), v[0][0], v[0][1]))

#!/usr/bin/env python3
"""Per-case view of a big switch: retail's cases beside our compiled cases, paired through the two jump tables (WORK_PACKAGES 4a, owner 2026-11-30).

usage (repo root): .venv/bin/python -I scripts/switch_cases.py OBJ SYMBOL-SUBSTRING 0xRETAIL [--all] [--names PLUGIN]
  OBJ      a compiled Borland object (the function must be in _TEXT, the table inline after the `jmp [reg*4+table]`, Borland's form)
  SYMBOL   a substring of the public name (as objdis.py takes it), e.g. @GFXPlugin@consoleCallback
  0xRETAIL the retail function start; its end = the next function start (tables/function_names_retail.csv), or the compiled size + 64
  --all    print every case (default: the cases that differ, then a summary)
  --frame  mask [ebp +- N] too: the shape of each case with the frame layout aside (a big switch's locals line up only when every case
           exists; without --frame one frame difference makes every case DIFF)
  --regs   mask the general registers too (ebp/esp kept): with --frame, a case that reads EXACT differs in register choice and frame only
  --case V  print the differing hunks of the case with value V (normalised; retail left, ours right; first 12 hunks; 2026-11-30)
  --names PLUGIN  case value -> console command name from tables/command_handlers_retail.csv (plugin column, e.g. HercPlugin)
Each table, its `cmp reg, N` and a bias (`sub/add/dec/lea` just before) give case value -> address; a case's body runs from its address to the
next distinct case address of the same function (the last one: to the table or the function end). Both bodies are disassembled and
compared instruction by instruction with every address masked (compiled: fixup sites; retail: immediates/displacements in 0x400000-0x7fffff;
branch targets: relative to the case start, so a case that is equal but sits elsewhere reads equal). Per case: retail size, our size,
EXACT / SIZE= (same size, other instructions) / DIFF, and the share of equal instructions (difflib, of retail's count).
Why: HercPlugin consoleCallback 0x4a5268 had two runs at 24.2% (port_file.py) with no per-case view; DatPlugin and ESBasePlugin wait with it.
Jumps that leave the case body read `OUT` (2026-11-30, round 2 of the HercPlugin use: the jump to the shared exit had a different offset
in every case of a function of another size, so no case could read EXACT there).
Limits: one-level tables only (a byte index table before the dword table, or a compare tree, is reported and stops the tool); a case shared by
several values is one body (values listed together); fall-through between cases counts in the earlier case.

GATE (2026-11-30, 130th; known truth: GFXPlugin::consoleCallback 0x599a14, swapped, gfxPlugin.cpp): round 1 read 19 of 20 EXACT (one retail case
disassembled from the function start ran through the inline table: desynced); round 2 disassembles each case from its own start: 20 of 20
EXACT, 3848 of 3848 B; the object with one immediate of case 9 changed in memory: case 9 the only non-EXACT row (SIZE=, 97.7%). Gate met.
First use: HercPlugin 0x4a5268 (work/hercplugin3/hercPlugin_p3.obj): 52-entry tables pair, 44 distinct bodies, 0 EXACT; --frame: 0 EXACT
still, same size 6 (21, 40, 41/42 at 89-90%), cases 23 setTurretOwner / 24 setHercOwner retail 1780/1437 B against ours 761/761 (values
after the bias fix below). --names reads the plugin's ids from
tables/command_handlers_retail.csv as they are; checked for HercPlugin (2026-11-30): its 47 ids equal the swapped init's 47 addCommand calls
(hercPlugin_p1.cpp). Retail has bodies for values 0, 1, 2, 6, 11, 12, 13, 47 that init registers under no name (commands not registered
in 1.000, or reached another way); ids 52-59 (6 commands) lie outside the 52-entry table: handled before the jmp.
WRONG, corrected the same day: retail biases the id (`add edx, -8`) and round 1 read no negative bias, so every HercPlugin value and name
above was off by 8. --regs (2026-11-30, round 2 of the tool, its last): GFXPlugin 20 of 20 EXACT with --frame --regs (no false difference);
HercPlugin with OUT + --frame --regs: EXACT 3 of 44 (21 setShapeVisibility, 40 combatCamera, 41/42 targetPrimaryCamera; 911 B: register
choice and frame only), the other 41 differ in code (case 17 orderSquadMate lacks retail's argc check + usage printf). With the fix: values 8-59, every registered id has its case; GFXPlugin (bias 0) unchanged, 20 of 20 EXACT.
"""
import bisect, csv, difflib, os, re, struct, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
try: import capstone
except ImportError:
    _v = ROOT + '/.venv/bin/python'
    if not os.path.exists(_v) or sys.prefix != sys.base_prefix: raise
    os.execv(_v, [_v, '-I'] + sys.argv)
import calibrate as c

MD = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
REGS = False       # --regs: register names masked too (register choice aside)
FRAME = False      # --frame: [ebp +- N] masked too (frame layout aside: the case's shape only)
JT = re.compile(r'dword ptr \[(e\w\w)\*4 \+ (0x[0-9a-f]+|\d+)\]')


def find_switch(ins, rd32):
    """ins: instructions of the function; rd32(addr) reads a dword. -> (table addr, {value: case addr}, default addr, bias) or exit."""
    for k, i in enumerate(ins):
        if i.mnemonic != 'jmp': continue
        m = JT.search(i.op_str)
        if not m: continue
        reg, tab = m.group(1), int(m.group(2), 0)
        n, bias, dflt = None, 0, None
        for j in range(k - 1, max(-1, k - 8), -1):
            p = ins[j]
            if p.mnemonic == 'ja' and dflt is None: dflt = int(p.op_str, 0)
            if p.mnemonic == 'cmp' and p.op_str.startswith(reg + ',') and n is None:
                n = int(p.op_str.split(',')[1], 0) + 1
            elif n is not None and p.op_str.startswith(reg + ','):
                v = p.op_str.split(',')[1].strip()
                if re.match(r'^-?(0x[0-9a-f]+|\d+)$', v):       # capstone prints `add edx, -8` (HercPlugin): the sign was missed in round 1
                    k = int(v, 0) & 0xffffffff
                    if k > 0x7fffffff: k -= 1 << 32
                    if p.mnemonic == 'sub': bias = k
                    elif p.mnemonic == 'add': bias = -k
                break
            elif n is not None and p.mnemonic == 'dec' and p.op_str == reg: bias = 1; break
            elif n is not None and p.mnemonic == 'movzx' and 'byte ptr' in p.op_str:
                sys.exit('two-level switch (byte index table) at %#x: not handled' % p.address)
        if n is None: sys.exit('jump table at %#x without a `cmp %s, N` in the 8 instructions before it' % (i.address, reg))
        return tab, {v + bias: rd32(tab + 4 * v) for v in range(n)}, dflt, bias
    sys.exit('no `jmp dword ptr [reg*4 + table]` in the function')


def norm(ins, base, masked, fin=None):
    """-> list of normalized instruction strings for a case body starting at base."""
    out = []
    for i in ins:
        op = i.op_str; br = False
        if i.mnemonic.startswith('j') or i.mnemonic in ('call', 'loop'):
            if re.match(r'^0x[0-9a-f]+$', op):
                t = int(op, 16); br = True
                op = 'CALL' if i.mnemonic == 'call' else ('OUT' if fin is not None and not base <= t < fin else 'L%+d' % (t - base))
                # OUT: a jump out of the case body (the shared exit, another case): its offset depends on the whole function's size
        if masked(i) and not br:
            op = re.sub(r'(?<![*\w])(0x[0-9a-f]+|\d+)\b', 'A', op)     # every number of a relocated instruction (an extern's is 0 in the object)
        if REGS: op = re.sub(r'\b(e[abcd]x|e[sd]i|[abcd][lhx]|[sd]il?)\b', 'R', op)
        if FRAME: op = re.sub(r'\[ebp ([-+]) (0x[0-9a-f]+|\d+)\]', r'[ebp \1 F]', op)
        out.append(i.mnemonic + ' ' + op)
    return out


def bodies(cases, tab, start, end):
    """-> {case addr: (begin, finish)} sorted; finish = next distinct case address, the table if it is after, or end."""
    addrs = sorted(set(a for a in cases.values() if start <= a < end))
    stops = sorted(set(addrs + [end] + ([tab] if start < tab < end else [])))
    return {a: (a, stops[bisect.bisect_right(stops, a)]) for a in addrs}


def main(a):
    global FRAME, REGS
    show_all = '--all' in a
    if show_all: a.remove('--all')
    if '--frame' in a: a.remove('--frame'); FRAME = True
    if '--regs' in a: a.remove('--regs'); REGS = True
    plugin = None; one = None
    if '--case' in a:
        k = a.index('--case'); one = int(a[k + 1], 0); del a[k:k + 2]
    if '--names' in a:
        k = a.index('--names'); plugin = a[k + 1]; del a[k:k + 2]
    if len(a) != 3: sys.exit(__doc__)
    obj, want, raddr = a[0], a[1], int(a[2], 16)
    pubs, segs, fix, names = c.parse_omf(obj)
    ti = [si for si, sn in names.items() if sn == '_TEXT']
    if not ti: sys.exit('no _TEXT in ' + obj)
    ti = ti[0]; seg = bytes(segs[ti])
    lst = sorted((o, n) for n, (s, o) in pubs.items() if s == ti)
    hit = [(k, o, n) for k, (o, n) in enumerate(lst) if want in n]
    if len(hit) != 1: sys.exit('%d publics match %r: %s' % (len(hit), want, ', '.join(n for _, _, n in hit[:6])))
    k, off, nm = hit[0]
    end = lst[k + 1][0] if k + 1 < len(lst) else len(seg)
    fx = fix[ti]
    cins = list(MD.disasm(seg[off:end], off))
    ctab, ccases, cdef, cb = find_switch(cins, lambda x: struct.unpack_from('<I', seg, x)[0])
    # retail
    exe = c.load_exe()
    starts = sorted(int(r['addr'], 16) for r in csv.DictReader(open(ROOT + '/tables/function_names_retail.csv')) if r.get('addr', '').startswith('0x'))
    j = bisect.bisect_right(starts, raddr)
    rend = starts[j] if j < len(starts) else raddr + (end - off) + 64
    rb = c.retail_bytes(exe, raddr, rend - raddr)
    rins = list(MD.disasm(rb, raddr))
    rtab, rcases, rdef, rbias = find_switch(rins, lambda x: struct.unpack('<I', c.retail_bytes(exe, x, 4))[0])
    print('%s: ours %d B, table at +%#x, %d entries, bias %d | retail %#x: %d B, table %#x, %d entries, bias %d' % (
        nm, end - off, ctab - off, len(ccases), cb, raddr, rend - raddr, rtab, len(rcases), rbias))
    if set(ccases) != set(rcases):
        print('CASE VALUES DIFFER: only ours %s; only retail %s' % (sorted(set(ccases) - set(rcases)), sorted(set(rcases) - set(ccases))))
    cmd = {}
    if plugin:
        for r in csv.DictReader(open(ROOT + '/tables/command_handlers_retail.csv')):
            if r['plugin'] == plugin:
                try: cmd[int(r['command_id'])] = r['command']
                except ValueError: pass
    cbod, rbod = bodies(ccases, ctab, off, end), bodies(rcases, rtab, raddr, rend)
    cmask = lambda i: any(x in fx for x in range(i.address, i.address + i.size))
    rmask = lambda i: bool(re.search(r'0x[4-7][0-9a-f]{5}\b', i.op_str))
    # group values by retail case address
    groups = {}
    for v in sorted(rcases): groups.setdefault(rcases[v], []).append(v)
    tot = [0, 0, 0, 0]; rows = []
    for ra, vals in sorted(groups.items(), key=lambda kv: kv[1][0]):
        if ra == rdef: continue
        ca = ccases.get(vals[0])
        rbeg, rfin = rbod.get(ra, (ra, ra))
        ri = list(MD.disasm(c.retail_bytes(exe, rbeg, rfin - rbeg), rbeg))     # from the case start: a linear pass over the inline table desyncs
        if ca is None or ca == cdef or ca not in cbod:
            rows.append((vals, rfin - rbeg, 0, 'MISSING', 0.0)); tot[0] += rfin - rbeg; continue
        cbeg, cfin = cbod[ca]
        ci = list(MD.disasm(seg[cbeg:cfin], cbeg))
        rn, cn = norm(ri, rbeg, rmask, rfin), norm(ci, cbeg, cmask, cfin)
        sm = difflib.SequenceMatcher(None, rn, cn, autojunk=False)
        eq = sum(b.size for b in sm.get_matching_blocks())
        share = eq / len(rn) if rn else 1.0
        rs, cs = rfin - rbeg, cfin - cbeg
        verdict = 'EXACT' if rn == cn and rs == cs else ('SIZE=' if rs == cs else 'DIFF')
        rows.append((vals, rs, cs, verdict, share))
        if one in vals:                                                  # --case V: the differing hunks, retail left, ours right
            print('case %s: retail %#x-%#x, ours +%#x-+%#x' % (vals, rbeg, rfin, cbeg, cfin))
            ri_, ci_ = [i for i in ri if i.address < rfin], [i for i in ci if i.address < cfin]
            shown = 0
            for tag, i1, i2, j1, j2 in sm.get_opcodes():
                if tag == 'equal': continue
                print('-- %s retail %#x / ours +%#x' % (tag, ri_[i1].address if i1 < len(ri_) else rfin, ci_[j1].address if j1 < len(ci_) else cfin))
                for k in range(max(i2 - i1, j2 - j1)):
                    l = rn[i1 + k] if i1 + k < i2 else ''; r = cn[j1 + k] if j1 + k < j2 else ''
                    print('   %-38s | %s' % (str(l)[:38], str(r)[:38]))
                shown += 1
                if shown >= 12: print('   (first 12 hunks)'); break
        tot[0] += rs; tot[1] += rs if verdict == 'EXACT' else 0; tot[2] += 1 if verdict == 'EXACT' else 0; tot[3] += 1
    print('%-14s %-22s %6s %6s  %-7s %s' % ('values', 'command', 'retail', 'ours', 'verdict', 'equal instr'))
    for vals, rs, cs, v, sh in rows:
        if show_all or v != 'EXACT':
            print('%-14s %-22s %6d %6d  %-7s %5.1f%%' % (','.join(map(str, vals))[:14], cmd.get(vals[0], '')[:22], rs, cs, v, 100 * sh))
    print('cases %d (retail distinct bodies, default aside): EXACT %d of %d present; %d missing; bytes in EXACT cases %d of %d (%.1f%%)' % (
        len(rows), tot[2], tot[3], len(rows) - tot[3], tot[1], tot[0], 100.0 * tot[1] / max(1, tot[0])))


if __name__ == '__main__':
    main(sys.argv[1:])

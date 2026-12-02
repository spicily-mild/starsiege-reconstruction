#!/usr/bin/env python3
"""Join the column names of the 1999 data scripts (dat*.cs) with the record offsets that retail 1.000 stores them to.

usage: .venv/bin/python -I scripts/datcs_columns.py [--csv] [COMMAND ...]      [venv] (capstone)
       .venv/bin/python -I scripts/datcs_columns.py --export   writes tables/datcs_columns_retail.csv, the form that goes to the other projects
         (request S-029, 2026-12-02): no header columns; per row names_in_comment / args_in_calls, conf_store, conf_name, note; and one row per
         argument of the stock calls that has NO store row: kind `not_read` (its slot [ebx+4n] is no operand in the case), `read_in_loop` (the case
         indexes the slots with a register) or `read_no_store` (read, but no store
         found in a straight line: a key, a test, a store in a branch). Rule of the numbers: conf_store 0.9 for the first store of an argument,
         0.4 for later stores that carry the same argument (a derived value or a stale tag; 0.6 after a letter switch), 0.7 not_read, 0.5 read_no_store, 0.2 less when the
         argv pointer itself is passed on in the case; conf_name 0.9 when the comment line has as many names as the calls have arguments
         (the most common count), else 0.5. EXPORT GATE: see the line `export gate` it prints (value of the last run at the end of this text).
For every DatPlugin command (register function 0x40ff00, tables/console_commands_retail.csv, ids = the jump-table index of
DatPlugin::consoleCallback 0x41092c, table at 0x410950): (a) the column names from the `//` comment line above the command's calls in
the unmodified 1999 scripts (data/extract/pick_oct28/data1_files/scripts, the most common comment line wins; argc = the largest
argument count seen); (b) from the case code, a linear taint walk: `mov R,[ebx+4n]` makes R argv[n] (column k = argv[k+1]); atoi 0x6ae17c / atof
0x6ae168 / other calls pass the tag on (kind int / float / call_ADDR); `mov [R+d],X` and `fstp [R+d]` of a tagged value store argv[n] at
record offset d; a `movsx R,byte [argv]` letter switch followed by constant stores is kind `letter`; `rep movs` / strcpy-type calls
with an argv and an `add R,imm` address are kind `string`; (c) the member name our recon header has at that offset (the `// +0xNN`
comments of the struct, read only; mapping command -> struct in STRUCTS below, one base class followed). Output table: tables/datcs_columns.csv
(command, argv, column, offset, kind, retail_addr, header_member, header_file, stand_in) and a printout.
Linear walk: branches are not followed, so a store in an unlikely arm is found but not told apart from the rest; a case that reads
no argv in a straight line gives no rows. Offsets below 0 and ebp/esp bases are ignored.
GATE (2026-12-01, 143rd): the 19 known WeaponData rows of recon/include/Weapon.h (newWeapon Sound_Tag +0x98, Damage +0xcc, Tech Base +0x94,
Description Tag +0x90, Size +0xa4, Shape +0xac; weaponInfo1 +0x9c, +0xa0, bitmaps +0x10/+0x30/+0x50/+0x70; weaponInfo2 +0x4/+0x8/+0xc;
weaponAmmo +0xa8, +0x134, +0x130, +0x138): see the score line printed by `--gate` (value in the last run below).
SCORE: 19 of 19 known rows (15 in the gate list + weaponAmmo's four offsets), reached in round 2 (round 1: 14 of 15, the Shape string copy missed and
a stale register tag gave a wrong +0xc row; fixes: last-argv-pointer memory for rep movs, tag age, xor/sub clear tags). Whole table: 94 commands,
514 rows, 11 stand-in rows. Known gaps: only the first, straight-line reading (a column stored through an fmul/fdiv chain keeps the argv of
its first load), no per-record struct for the vehicle commands (VehicleDefinition has no `// +0x` comments), the .cs comment line is the
most common one over all files and can disagree with the real arguments (the export's names_in_comment / args_in_calls say where).
CORRECTION 2026-12-02: newMine/newBomb are NOT shifted in the stock datProjectile.cs (25 names for 25 arguments, 19 for 19; the 14 column
names the two share land on the same offsets); what looked shifted are later stores that carry an argument's tag (newMine 21, newBomb 15).
EXPORT GATE (2026-12-02, 147th, two rounds): 514 of 514 store rows have their argument in the read scan; 3 of 3 `not_read` rows read by hand
in the case code (vehicleArtillery 1: three instructions, no argument; newArmor 2 Type; newMine 1 Abbr). Round 1 gave 78 not_read rows: 52 were
loops over the arguments (`[ebx+reg*4]`: now read_in_loop), 14 were extra words of a comment line (rows now stop at the stock calls' largest
argument count). Last run: 640 rows, 100 commands: 514 stores, 62 read_no_store, 52 read_in_loop, 12 not_read."""
import sys, os, re, csv, glob, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c
import capstone
from capstone.x86 import X86_OP_REG, X86_OP_MEM, X86_OP_IMM

SCRIPTS = ROOT + '/data/extract/pick_oct28/data1_files/scripts'
CB, TABLE, REG = 0x41092c, 0x410950, '0x40ff00'
ATOI, ATOF = 0x6ae17c, 0x6ae168

# command prefix -> (struct, header); first matching entry wins. Filled from the retail record sizes / definition_layouts.md.
STRUCTS = [
    (r'^(newWeapon|weapon)', 'WeaponData', 'Weapon.h'),
    (r'^(newHerc|herc|vehiclePilotable|vehicleArtillery)', 'VehicleDefinition', 'PlayerManager_p.h'),
    (r'^(newTank|Tank|tank)', 'VehicleDefinition', 'PlayerManager_p.h'),
    (r'^(newDrone|drone|newFlyer|Flyer|translucentCockpit)', 'VehicleDefinition', 'PlayerManager_p.h'),
    (r'^(newThermal)', 'ThermalDiffuserDefinition', 'mountable_p.h'),
    (r'^(newReactor|reactorInfo)', 'ReactorDefinition', 'mountable_p.h'),
    (r'^(newShield|shieldInfo)', 'ShieldDefinition', 'shieldState.h'),
    (r'^(newBullet|newMissile|newEnergy|newBeam|newMine|newBomb)', 'ProjectileData', 'Weapon.h'),
    (r'^(newMountable|mountInfo|newEngine|engineInfo|newSensor|sensor|newCloak|cloakInfo|newArmor|armorInfo)', 'MountableDefinition', 'mountable_p.h'),
]
STAND = re.compile(r'^(f|pad\w*|unk\w*|f[0-9a-fA-F]{2,}|flag[0-9a-fA-F]+|field\w*|sub\w*|name[0-9a-fA-F]+|value\w*|\w*_[0-9a-f]{2,3})$')

# ---------------------------------------------------------------- (a) the scripts
def split_cols(line):
    line = line.strip().lstrip('/#').strip('\t ')
    return [x.strip() for x in re.split(r'\t+|\s{2,}', line)]

ARGN = collections.defaultdict(collections.Counter)   # command -> argument count -> calls (filled by script_columns)
def script_columns():
    calls = collections.defaultdict(collections.Counter)   # name -> comment line -> count
    argc = collections.defaultdict(int)
    for f in glob.glob(SCRIPTS + '/dat*.cs'):
        lines = open(f, encoding='latin-1').read().replace('\r', '').split('\n')
        for i, ln in enumerate(lines):
            m = re.match(r'\s*(\w+)\s*\(', ln)
            if not m or ln.lstrip().startswith(('//', '#')): continue
            name = m.group(1)
            body = ln[m.end():].split(');')[0]
            n = len([x for x in body.split(',')]) if body.strip() else 0
            argc[name] = max(argc[name], n)
            ARGN[name][n] += 1
            j = i - 1
            while j >= 0 and lines[j].strip() == '': j -= 1
            if j >= 0 and lines[j].lstrip().startswith(('//', '#')) and len(split_cols(lines[j])) >= 2:
                calls[name][lines[j]] += 1
    cols = {}
    for name, cnt in calls.items():
        cols[name] = split_cols(cnt.most_common(1)[0][0])
        while cols[name] and cols[name][-1] == '': cols[name].pop()
    return cols, argc

# ---------------------------------------------------------------- (b) the retail cases
exe = c.load_exe()
cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); cs.detail = True
def u32(a): return int.from_bytes(c.retail_bytes(exe, a, 4), 'little')

def case_ranges():
    tg = [u32(TABLE + 4 * i) for i in range(0x79)]
    end_default = 0x418881
    ups = sorted(set(tg) | {end_default})
    out = {}
    for i, t in enumerate(tg):
        nxt = [u for u in ups if u > t]
        out[i] = (t, nxt[0] if nxt else t + 0x400)
    return out

def reg_of(op, i): return i.reg_name(op.reg) if op.type == X86_OP_REG else None
def full(r):
    m = {'al': 'eax', 'ax': 'eax', 'cl': 'ecx', 'cx': 'ecx', 'dl': 'edx', 'dx': 'edx', 'bl': 'ebx', 'bx': 'ebx'}
    return m.get(r, r)

def walk(a, b):
    """-> list of (argv, offset, kind, addr)"""
    code = c.retail_bytes(exe, a, b - a)
    tag = {}                  # reg or ('L',disp) -> (argv, kind)
    addr = {}                 # reg -> offset (address of a record member)
    pushes = []
    fpu = None
    charargs = None
    out = []
    seen = set()
    def emit(k, off, kind, ad):
        if off < 0 or off > 0x1000: return
        key = (k, off)
        if key in seen: return
        seen.add(key); out.append((k, off, kind, ad))
    n = 0; age = {}; lastptr = (None, 0)
    for i in cs.disasm(code, a):
        n += 1
        mn, ops, ad = i.mnemonic, i.operands, i.address
        def mem(op):
            return (full(i.reg_name(op.mem.base)) if op.mem.base else None, op.mem.disp, op.mem.index)
        def memtag(op):
            bs, d, ix = mem(op)
            if bs == 'ebp' and ix == 0: return tag.get(('L', d))
            return None
        def val(op):
            if op.type == X86_OP_REG: return tag.get(full(i.reg_name(op.reg)))
            if op.type == X86_OP_MEM:
                bs, d, ix = mem(op)
                if bs == 'ebx' and not ix and d >= 4 and d % 4 == 0: return (d // 4, 'ptr')
                return memtag(op)
            return None
        if mn == 'mov' and len(ops) == 2:
            d, s = ops
            if d.type == X86_OP_REG:
                r = full(i.reg_name(d.reg)); v = val(s)
                if v: tag[r] = v; age[r] = n
                if v and v[1] == 'ptr': lastptr = (v[0], n)
                else: tag.pop(r, None)
                addr.pop(r, None)
                if s.type == X86_OP_REG and full(i.reg_name(s.reg)) in addr: addr[r] = addr[full(i.reg_name(s.reg))]
                if s.type == X86_OP_MEM and v and v[1] == 'ptr' and False: pass
                if mn == 'mov' and v and v[1] == 'ptr': charargs = None if charargs and charargs != v[0] else charargs
            elif d.type == X86_OP_MEM:
                bs, dp, ix = mem(d)
                if s.type == X86_OP_REG and val(s):
                    v = val(s)
                    if bs == 'ebp' and not ix: tag[('L', dp)] = v
                    elif bs not in ('ebp', 'esp') and dp >= 0 and not ix:
                        emit(v[0], dp, v[1], ad)
                elif bs == 'ebp' and not ix: tag.pop(('L', dp), None)
                elif charargs and bs not in ('ebp', 'esp') and dp > 0 and not ix and s.type in (X86_OP_IMM, X86_OP_REG):
                    emit(charargs, dp, 'letter', ad)
        elif mn == 'movsx' and len(ops) == 2 and ops[1].type == X86_OP_MEM:
            bs, dp, ix = mem(ops[1])
            v = tag.get(bs) if bs else None
            if v and v[1] == 'ptr':
                charargs = v[0]; tag[full(i.reg_name(ops[0].reg))] = (v[0], 'char')
        elif mn == 'push' and ops:
            o = ops[0]
            pushes.append(val(o) if o.type != X86_OP_IMM else None)
            if o.type == X86_OP_REG and full(i.reg_name(o.reg)) in addr: pushes[-1] = ('A', addr[full(i.reg_name(o.reg))])
        elif mn == 'call':
            tgt = ops[0].imm if ops[0].type == X86_OP_IMM else None
            args = [p for p in pushes if p] + [tag[r] for r in ('eax', 'edx', 'ecx') if r in tag and n - age.get(r, -99) < 4]
            av = [p for p in args if p[0] != 'A' and not isinstance(p[0], str)]
            ad_ = [p for p in args if p[0] == 'A']
            k = av[0][0] if av else None
            if k is not None and ad_ and tgt not in (ATOI, ATOF):
                emit(k, ad_[0][1], 'string', ad)
            for r in ('eax', 'edx', 'ecx'): tag.pop(r, None)
            if k is not None:
                kind = 'int' if tgt == ATOI else 'float' if tgt == ATOF else 'call_%x' % (tgt or 0)
                if tgt == ATOF: fpu = (k, 'float')
                else: tag['eax'] = (k, kind)
            pushes = []; charargs = None
        elif mn == 'fild' and ops and ops[0].type == X86_OP_MEM:
            v = memtag(ops[0]); fpu = (v[0], 'float(int)') if v else None
        elif mn in ('fstp', 'fst') and ops and ops[0].type == X86_OP_MEM and fpu:
            bs, dp, ix = mem(ops[0])
            if bs not in ('ebp', 'esp', None) and dp >= 0: emit(fpu[0], dp, fpu[1], ad)
        elif mn in ('xor', 'sub', 'and', 'or', 'shl', 'sar', 'shr', 'inc', 'dec', 'imul', 'neg', 'not', 'pop', 'sbb', 'adc') and ops and ops[0].type == X86_OP_REG and not (mn == 'sub' and False):
            tag.pop(full(i.reg_name(ops[0].reg)), None)
        elif mn in ('add', 'lea') and len(ops) == 2 and ops[0].type == X86_OP_REG:
            r = full(i.reg_name(ops[0].reg))
            tag.pop(r, None) if mn == 'lea' else None
            if mn == 'add' and ops[1].type == X86_OP_IMM and ops[1].imm > 0 and r not in tag: addr.pop(r, None); addr[r] = ops[1].imm
            if mn == 'lea' and ops[1].type == X86_OP_MEM:
                bs, dp, ix = mem(ops[1])
                if bs not in ('ebp', 'esp', None) and dp > 0: addr.pop(r, None); addr[r] = dp
        elif mn == 'movs' or mn.startswith('rep'):
            if 'movs' in i.mnemonic + ' ' + i.op_str:
                if lastptr[0] and n - lastptr[1] < 30 and addr: emit(lastptr[0], list(addr.values())[-1], 'string', ad)
        elif mn == 'xchg': pass
    # a letter store of a constant at an offset another argument also fills is a default, not the column
    byoff = collections.defaultdict(set)
    for k, off, kind, ad in out: byoff[off].add(kind)
    return [r for r in out if not (r[2] == 'letter' and len(byoff[r[1]]) > 1)]

# ---------------------------------------------------------------- (c) header members
def argv_reads(a, b):
    """-> (argv indices whose slot [ebx+4n] is an operand in the case, True when ebx itself is pushed or copied, bytes decoded,
    True when a slot is read through an index register: a loop over the arguments)"""
    code = c.retail_bytes(exe, a, b - a)
    reads, passed, end, looped = set(), False, a, False
    for i in cs.disasm(code, a):
        end = i.address + i.size
        for k, op in enumerate(i.operands):
            if op.type == X86_OP_MEM:
                if op.mem.base and i.reg_name(op.mem.base) == 'ebx' and op.mem.index: looped = True
                elif op.mem.base and i.reg_name(op.mem.base) == 'ebx' and op.mem.disp >= 4 and op.mem.disp % 4 == 0:
                    reads.add(op.mem.disp // 4)
            elif op.type == X86_OP_REG and i.reg_name(op.reg) == 'ebx' and (i.mnemonic == 'push' or (i.mnemonic == 'mov' and k == 1)):
                passed = True
    return reads, passed, end - a, looped

def export_rows(res, cols, argc, rng, cmds):
    """the public table: see --export in the module text"""
    cid_of = {v: k for k, v in cmds.items()}
    by = collections.defaultdict(list)
    for r in res: by[r[0]].append(r)
    out, gate_ok, gate_n, short = [], 0, 0, []
    for name in sorted(cid_of, key=lambda n: cid_of[n]):
        a, b = rng[cid_of[name]]
        reads, passed, dec, looped = argv_reads(a, b)
        if dec < b - a: short.append(name)
        cl = cols.get(name, [])
        common = ARGN[name].most_common(1)[0][0] if ARGN[name] else 0
        cname = 0.9 if cl and len(cl) == common else 0.5
        nnote = '' if cname == 0.9 else 'the comment line has %d names, the calls have %d arguments: the name may belong to a neighbour' % (len(cl), common)
        first = {}
        for r in by[name]:
            k, ad = r[1], int(r[5], 16)
            if k not in first or ad < first[k]: first[k] = ad
        have = set()
        for r in by[name]:
            _, k, col, off, kind, ad = r[:6]
            have.add(k); gate_n += 1; gate_ok += (k in reads or looped)
            cs_, notes = 0.9, []
            if int(ad, 16) != first[k] and kind == 'letter':
                cs_ = 0.6; notes.append('a further constant store after the letter switch: a letter may set several members')
            elif int(ad, 16) != first[k]:
                cs_ = 0.4; notes.append('a later store that carries this argument: a derived value or a stale tag, check the address')
            if kind == 'float(int)': notes.append('read as a whole number and stored as a float: a fraction in the file is cut')
            if kind == 'int': notes.append('read as a whole number: a fraction in the file is cut')
            if kind == 'letter': notes.append('a letter switch: the first letter picks a constant')
            if kind.startswith('call_'): notes.append('the value passes through the function at 0x%s before the store' % kind[5:])
            if k > common and common: notes.append('no stock call gives this argument')
            if col and nnote: notes.append(nnote)
            if dec < b - a: cs_ -= 0.2; notes.append('the case was decoded only to 0x%x of 0x%x' % (a + dec, b))
            out.append((name, k, col, off, kind, ad, len(cl), common, '%.1f' % cs_, ('%.1f' % cname) if col else '', '; '.join(notes)))
        for k in range(1, argc.get(name, 0) + 1):          # the arguments the stock calls give; extra words of a comment line are no columns
            if k in have: continue
            col = cl[k - 1] if k <= len(cl) else ''
            kind = 'read_no_store' if k in reads else 'read_in_loop' if looped else 'not_read'
            cs_ = 0.5 if k in reads or looped else 0.7
            notes = ['read in the case, no store found in a straight line: a key, a test, or a store in a branch'] if k in reads else \
                    ['the case reads its arguments through an index register (a loop): what each becomes is not followed'] if looped else \
                    ['its slot is no operand anywhere in the case: the command does not read it']
            if passed: cs_ -= 0.2; notes.append('the argv pointer itself is passed on in the case: a callee may read it')
            if dec < b - a: cs_ -= 0.2; notes.append('the case was decoded only to 0x%x of 0x%x' % (a + dec, b))
            if col and nnote: notes.append(nnote)
            out.append((name, k, col, '', kind, '', len(cl), common, '%.1f' % cs_, ('%.1f' % cname) if col else '', '; '.join(notes)))
    out.sort(key=lambda r: (cid_of[r[0]], r[1], int(r[5], 16) if r[5] else 0))
    kinds = collections.Counter(r[4] for r in out)
    print('export gate: %d of %d store rows have their argument in the read scan (the scan must find every load the walk found); '
          'cases not decoded to their end: %d %s' % (gate_ok, gate_n, len(short), short[:6]))
    print('export: %d rows, %d commands; %s' % (len(out), len({r[0] for r in out}), ', '.join('%s %d' % kv for kv in kinds.most_common())))
    return out

def header_members(struct, hdr, depth=0):
    txt = ''
    for f in [ROOT + '/recon/include/' + hdr] + glob.glob(ROOT + '/recon/include/*.h'):
        if not os.path.exists(f): continue
        t = open(f, encoding='latin-1').read()
        m = re.search(r'\b(?:struct|class)\s+' + struct + r'\b[^;{]*\{', t)
        if m: txt = t; break
    if not txt: return {}, None
    i = m.end(); n = 1; j = i
    while j < len(txt) and n:
        n += (txt[j] == '{') - (txt[j] == '}'); j += 1
    body = txt[i:j]
    mem = {}
    for ln in body.split('\n'):
        mm = re.search(r'((?:\w+(?:\[[^\]]*\])?\s*,\s*)*\w+)(?:\[[^\]]*\])?\s*;\s*//\s*\+0x([0-9a-fA-F]+)', ln)
        if mm:
            names = [x.strip() for x in mm.group(1).split(',')]
            for q, nm in enumerate(names):               # `float a, b, c;  // +0xb4..`: 4 bytes each
                mem.setdefault(int(mm.group(2), 16) + 4 * q, nm.split()[-1] if nm.split() else nm)
    base = re.search(r':\s*(?:public\s+)?(\w+)', m.group(0))
    if base and depth < 2:
        bm, _ = header_members(base.group(1), hdr, depth + 1)
        for k, v in bm.items(): mem.setdefault(k, v)
    return mem, f

def main():
    args = [x for x in sys.argv[1:] if not x.startswith('--')]
    cols, argc = script_columns()
    rows = list(csv.DictReader(open(ROOT + '/tables/console_commands_retail.csv', encoding='latin-1')))
    cmds = {int(r['command_id_retail']): r['name'] for r in rows if r['register_func_retail'] == REG and r['command_id_retail'].isdigit()}
    rng = case_ranges()
    hdr_cache = {}
    res = []
    for cid in sorted(cmds):
        name = cmds[cid]
        if args and name not in args: continue
        st = next(((s, h) for p, s, h in STRUCTS if re.search(p, name)), None)
        if st and st not in hdr_cache: hdr_cache[st] = header_members(*st)
        mem, hf = hdr_cache.get(st, ({}, None))
        a, b = rng[cid]
        cl = cols.get(name, [])
        for k, off, kind, ad in sorted(walk(a, b), key=lambda x: (x[0], x[1])):
            col = cl[k - 1] if 1 <= k <= len(cl) else ''
            hm = mem.get(off, '') if st else ''
            res.append((name, k, col, '0x%x' % off, kind, '0x%x' % ad, hm, ('recon/include/' + os.path.basename(hf)) if hf and st else '',
                        'yes' if (hm and STAND.match(hm)) else ''))
    w = [max(len(str(r[i])) for r in res + [()] if r) for i in range(9)] if res else []
    for r in res: print('  '.join(str(x).ljust(w[i]) for i, x in enumerate(r)))
    ncmd = len({r[0] for r in res})
    print('\n%d commands with rows, %d rows, %d stand-in rows; %d commands have script columns' % (ncmd, len(res), sum(1 for r in res if r[8]), len(cols)))
    if '--gate' in sys.argv or not args:
        gate = [('newWeapon', 4, 0x98), ('newWeapon', 5, 0xcc), ('newWeapon', 6, 0x94), ('newWeapon', 7, 0x90), ('newWeapon', 3, 0xa4), ('newWeapon', 2, 0xac),
                ('weaponInfo1', 1, 0x9c), ('weaponInfo1', 2, 0xa0), ('weaponInfo1', 3, 0x10), ('weaponInfo1', 4, 0x30), ('weaponInfo1', 5, 0x50), ('weaponInfo1', 6, 0x70),
                ('weaponInfo2', 1, 4), ('weaponInfo2', 2, 8), ('weaponInfo2', 3, 0xc)]
        got = {(r[0], r[1], int(r[3], 16)) for r in res}
        ok = [g for g in gate if g in got]
        print('GATE: %d of %d known rows' % (len(ok), len(gate)))
        for g in gate:
            if g not in got: print('  missing', g)
        ammo = sorted(int(r[3], 16) for r in res if r[0] == 'weaponAmmo')
        print('weaponAmmo offsets:', [hex(x) for x in ammo])
    if '--export' in sys.argv and not args:
        with open(ROOT + '/tables/datcs_columns_retail.csv', 'w', newline='\n') as f:
            w = csv.writer(f, lineterminator='\n')
            w.writerow(['command', 'argv', 'column', 'offset', 'kind', 'retail_addr', 'names_in_comment', 'args_in_calls', 'conf_store', 'conf_name', 'note'])
            w.writerows(export_rows(res, cols, argc, rng, cmds))
    if '--csv' in sys.argv or not args:
        with open(ROOT + '/tables/datcs_columns.csv', 'w', newline='\n') as f:
            w = csv.writer(f, lineterminator='\n')
            w.writerow(['command', 'argv', 'column', 'offset', 'kind', 'retail_addr', 'header_member', 'header_file', 'stand_in'])
            w.writerows(res)
if __name__ == '__main__': main()

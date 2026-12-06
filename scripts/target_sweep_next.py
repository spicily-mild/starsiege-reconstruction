#!/usr/bin/env python3
"""Compare, for every function counted exact outside the relink, each call and global fixup with what retail holds at the paired place.

usage (repo root): .venv/bin/python -I scripts/target_sweep.py [--tier second|functional|all|swapped] [--every N] [--file F] [--objs DIR] [--map X.map] [--work DIR]
  --tier T     second     tables/second_tier.csv (recon files and twins; twins from recon/twins/<file>.cpp)
               functional tables/functional.csv (symbol found through tu_report: the row's address)
               all        second + functional (default)
               swapped    functions of swapped files (tools/swaps.txt active lines, objects from --objs, default work/m4): the no-false-alarm
                          truth; --every N takes every Nth active line (default 1)
  --file F     every EXACT/CALLS function of one source (a recon file stem, or a path to a .cpp in a folder named code/); verdict printed per row
  --objs DIR   where the swapped objects are (default work/m4)     --map FILE  the relink map (default work/retail_relink/x.map)
  --work DIR   scratch folder for objects (default $SS_WORK, else work/target_sweep)
MISSED (lead, 2026-12-06, the first use on a new part): an extern whose name is ALSO a public of another swapped file at another address read OK
(hostDelegate_x1f.cpp declared the file-local comparator compareNames 0x530f68 as an extern; another file's public compareNames is at 0x4aedb4,
the relink bound the push to that one, 24 bytes differed). FIXED 2026-12-06 (191st) as far as it could be found: known() accepted the UNION of the
publics of the swapped objects, the demangled link map and the name rows; now a name that an active swapped object defines is read ONLY from
those objects (the linker binds that public) and a name defined by two swapped files (two addresses) is WRONG "defined by two swapped files".
The seeded case reads WRONG with both addresses on today's map and objects; on the 191st's first run it ALREADY did (the first-use state, which
union of sources gave retail's 0x530f68, could not be rebuilt: no stale object or map left). swap_preflight.py still passes it.
BLIND TO (verifier, 2026-12-06): a wrong GLOBAL whose name has no known address (most data globals of second-tier and functional files are such
names: _squadVehicles, _gSquadTable, ...): it reads UNKNOWN, not WRONG; only names in the relink map, the swapped objects or the confident
name rows are judged. Truth 1 below is no measure of the name truth (its names come from the same relink); the UNKNOWN share per tier is.
2026-12-06 (191st): UNKNOWN data names are counted apart from calls (two counts per tier); names no map holds are judged against OUR records (seeds:
function_names_retail.csv at any confidence, placeholder_names.csv global rows, recon/ declarations `TYPE name; // ... 0xADDR`): a match counts OK
"by our records", a mismatch is INCONSISTENT (a function verdict). End of output: INCONSISTENT name (one name at two retail addresses, with files)
and INCONSISTENT address (two names at one address, or a name the map/our records give another name; files and the sources of the claims). Seeds
are low-confidence claims (a member name in a header comment shows up as a claimed name); they are evidence, never WRONG. Options --out FILE (csv
elsewhere), --swaps FILE (another swaps list), --start N (first active line, with --every). The count line holds every drop by reason, also the two
exceptions that were swallowed (swapped publics, compile attempts). fixups(): the OMF displacement field is empty in all 102,811 fixups of work/m4
(Borland writes the displacement into the data), the addend IS that dword: a displaced target (gSaveGame.flag16f0 = base + 0x16f0) is computed right.
Still left out: a fixup whose compiled and retail instructions pair at different lengths (unpaired); communals; names the seeds and map both lack.
GATE 2026-12-06 (191st): `.venv/bin/python -I scripts/probes/target_sweep_gate.py` prints GATE PASSED (swapped every 33: 435 functions, 0 WRONG, 0 UNKNOWN;
from line 17: 413 functions, 0 WRONG; 3 of 3 first-build seeds; compareNames; two-definition case; displaced right OK / index changed WRONG; data names).
Output: tables/target_sweep.csv (only for --tier all; other tiers write work/target_sweep_<tier>.csv) (addr,size,tier,file,symbol,fixups,ok,wrong,unknown,local,xt,unpaired,verdict,first_wrong; written for the
tiers run, not for --file), per tier the functions and bytes by verdict, the WRONG rows, the leave-out line last.
How: the compiled function's fixups come from obj_externs.fixups(); the retail target of each is read from the retail bytes (rel32: site + 4 +
value - addend; dir32: value - addend). A swapped function sits at text address + offset. Any other function is paired instruction by
instruction with `funcdiff.py --json` (alignment on n0, else n1, else n2: the first level where every row pairs; the retail site is the paired
row's address plus the offset inside the instruction; an instruction of another length counts as unpaired). The expected address of a name:
  (1) the relink: the link map's publics (names demangled with borland_demangle), and the publics of the swapped objects (exact names);
  (2) tables/function_names_retail.csv rows of confidence >= 85, by demangled name without arguments;
  (3) consistency: a name with no known address that reaches more than one target is listed ("ALIAS?") and stays UNKNOWN.
Per fixup: OK (the name's known address is retail's target), WRONG (known, and retail's target is another), UNKNOWN, LOCAL (own segment: literals,
statics, tables), COMM (a communal of the object: inline function, vtable; retail keeps one copy and the name has no single address), XT
(type descriptors: funcdiff's xt check). Per function: WRONG if one fixup is; else OK, or OK-WITH-UNKNOWN.
Left out: rows whose source is missing, does not compile, whose symbol or retail address is not found, functions funcdiff cannot pair (counted),
fixups outside a public function; the last output line counts all by reason. Addend `disp` of an OMF fixup is taken as 0 (fixups() omits it).
GATE (2026-12-06, round 1; one fix round not needed). Truth 1, no false alarms: 41 swapped files (every 33rd of the 1359 active lines of
tools/swaps.txt, objects of work/m4), 435 functions, 78,712 B, 1855 fixups of which 1011 judged: ZERO WRONG, 0 UNKNOWN (the link map names every
target; the first run had 96 UNKNOWN = 9.5% that were all Windows API thunks, now resolved through the retail import table).
  .venv/bin/python -I scripts/target_sweep.py --tier swapped --every 33
Truth 2, it sees a wrong target: three seeded copies (work/t190/target_sweep/program/code, edits in recon/notes/reports/tool_target_sweep_2026-12-06.md),
3 of 3 WRONG with the right names: herc_p1f stepIfDue() -> tick() (expected 0x49afbc Herc::tick, retail 0x49af74 = Herc::stepIfDue); herc_p1f
Vehicle::processQuery -> SimMovement::processQuery (expected 0x57f8e4 SimObject::processQuery, retail 0x46c7dc = Vehicle::processQuery);
simGuiHudChat_p3 hudChatShowAlways -> hudChatShowOverride in onRender (expected 0x6dc6f5, retail 0x6dc6f4).
  .venv/bin/python -I scripts/target_sweep.py --file work/t190/target_sweep/program/code/seedN_*.cpp
Rate on 2026-12-06 (second tier 100 of 102 rows, functional 85 of 93): see the report recon/notes/reports/tool_target_sweep_2026-12-06.md.
Cost: swapped 41 files 5 s; tiers second + functional 90 s (compiles 40 recon files and 6 twin files).
"""
import csv, collections, difflib, glob, json, os, re, shutil, struct, subprocess, sys, time
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT); sys.path.insert(0, ROOT + '/scripts')
import obj_externs, calibrate as c, delink, borland_demangle
PY = ROOT + '/.venv/bin/python'
A = sys.argv[1:]
def opt(k, d=None): return A[A.index(k) + 1] if k in A else d
TIER = opt('--tier', 'all'); EVERY = int(opt('--every', '1')); FILE = opt('--file'); OBJS = opt('--objs', 'work/m4')
MAP = opt('--map', 'work/retail_relink/x.map'); SWAPS = opt('--swaps', 'tools/swaps.txt'); START = int(opt('--start', '0')); OUT = opt('--out'); WORK = opt('--work', os.environ.get('SS_WORK', 'work/target_sweep')).rstrip('/')
os.makedirs(WORK + '/o', exist_ok=True)
pe = delink.PE(ROOT + '/data/builds/Starsiege_1000_retail.exe')
def rd32(va):
    for s in pe.secs:
        if s[1] <= va < s[1] + s[4]: return struct.unpack_from('<I', pe.d, s[3] + va - s[1])[0]
dem = {}
def demn(n):
    if n not in dem: dem[n] = borland_demangle.demangle(n)
    return dem[n]
left = collections.Counter()          # leave-out reasons
MAPLABEL = re.compile(r'@[A-Z]\d+_\d+')   # the linker's own labels for unnamed places in the map: not names of ours

def load_map():
    """-> ({demangled name: {addr}}, {addr: name}) of the Publics by Value part of an ILINK32 map (segment base + offset)"""
    by, at, base, part = collections.defaultdict(set), {}, {}, False
    if not os.path.exists(MAP): return by, at
    for l in open(MAP, errors='replace'):
        if 'Publics by Value' in l: part = True; continue
        m = re.match(r'\s*(\d{4}):([0-9A-F]{8})\s+(.+?)\s*$', l)
        if not m: continue
        if not part:
            mm = re.match(r'\s*\d{4}:([0-9A-F]{8})\s+[0-9A-F]{9}H\s+(\S+)', l)
            if mm: base[len(base) + 1] = int(mm.group(1), 16)
            continue
        sg = int(m.group(1))
        if sg in base and sg < 4:
            a = base[sg] + int(m.group(2), 16); by[m.group(3)].add(a)
            if a not in at or at[a].startswith(('@B', '___org')): at[a] = m.group(3)
    return by, at
MBY, MAT = load_map()
TBY, TAT = collections.defaultdict(set), {}       # tables/function_names_retail.csv: confident names by base name; any name by address
for r in csv.DictReader(open('tables/function_names_retail.csv')):
    if r['best_name']:
        a = int(r['addr'], 16); TAT[a] = r['best_name']
        if (r['confidence'] or '0').isdigit() and int(r['confidence']) >= 85: TBY[r['best_name']].add(a)
SEED = collections.defaultdict(dict)              # name (no leading _, no arguments) -> {address: where the claim is written}: OUR records at any confidence
def seed_names():
    """2026-12-06: names no map holds, from our own records: (1) tables/function_names_retail.csv at ANY confidence, (2) tables/placeholder_names.csv rows of
    kind global (the old name at its address), (3) recon/ declarations `[extern] TYPE name[...]; // ... 0xADDR` (the first 6-digit address of the comment)"""
    for a, nm in TAT.items(): SEED[nm.split('(')[0].strip().lstrip('_')].setdefault(a, 'function_names_retail.csv')
    for r in csv.DictReader(open('tables/placeholder_names.csv')):
        m = re.fullmatch(r'0x([0-9a-f]{6})', (r['offset_or_addr'] or '').strip())
        if m and r['kind'] == 'global':
            for nm in r['old_name'].split(' / '): SEED[nm.split('::')[0].strip().lstrip('_')].setdefault(int(m.group(1), 16), 'placeholder_names.csv')
    pat = re.compile(r'^\s*(?:extern\s+)?(?:(?:const|static|volatile|unsigned)\s+)*[A-Za-z_][\w:<>]*[\s\*&]+([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*(?:=[^;]*)?;\s*//.*?\b0x([0-9a-f]{6})\b')
    for f in glob.glob('recon/**/*.cpp', recursive=True) + glob.glob('recon/**/*.h', recursive=True):
        if '/notes/' in f or '/twins/' in f or '/code/' not in f and '/include/' not in f: continue
        for l in open(f, errors='replace'):
            m = pat.match(l)
            if m and '(' not in l.split('//')[0]: SEED[m.group(1)].setdefault(int(m.group(2), 16), os.path.basename(f))
seed_names()
def seeded(n):
    d = demn(n); return SEED.get(d.split('(')[0].strip().lstrip('_'), {})
DEFSRC = collections.defaultdict(dict)            # exact mangled name -> {address: swapped source}
DEFS = collections.defaultdict(set)               # exact mangled name -> addresses, publics of the swapped objects
SWAPPED = []
for l in open(SWAPS):
    if not l.strip() or l.lstrip().startswith('#'): continue
    f = l.split(); stem = os.path.basename(f[0]).rsplit('.', 1)[0]
    objs = glob.glob('%s/**/%s.obj' % (OBJS, stem), recursive=True) or glob.glob('work/m4/%s.obj' % stem)
    if not objs: left['swapped line without an object'] += 1; continue
    da = int(f[2], 16) if len(f) > 2 and re.fullmatch(r'[0-9a-fA-F]+', f[2]) else None
    SWAPPED.append((f[0], max(objs, key=os.path.getmtime), int(f[1], 16), da))
for src, obj, ta, da in SWAPPED:
    try: pubs, segs, fix, names = c.parse_omf(obj)
    except Exception as e: left['swapped object unreadable for the publics (%s)' % type(e).__name__] += 1; continue
    for nm, (si, off) in pubs.items():
        a_ = ta + off if names.get(si) == '_TEXT' else da + off if names.get(si) == '_DATA' and da is not None else None
        if a_ is not None: DEFS[nm].add(a_); DEFSRC[nm][a_] = os.path.basename(src)

def load_imports():
    """-> {iat slot address: API name} from the retail import directory (a thunk `jmp [slot]` is how the API is reached)"""
    d = pe.d; lf = struct.unpack_from('<I', d, 0x3c)[0]; opt = lf + 24; base = struct.unpack_from('<I', d, opt + 28)[0]
    rva = struct.unpack_from('<I', d, opt + 96 + 8)[0]; out = {}
    def at(va):
        for s_ in pe.secs:
            if s_[1] <= va < s_[1] + s_[4]: return s_[3] + va - s_[1]
    o = at(base + rva)
    while o is not None and struct.unpack_from('<I', d, o + 12)[0]:
        ilt, nm, iat = struct.unpack_from('<I', d, o)[0], struct.unpack_from('<I', d, o + 12)[0], struct.unpack_from('<I', d, o + 16)[0]
        t = at(base + (ilt or iat)); k = 0
        while t is not None:
            v = struct.unpack_from('<I', d, t + 4 * k)[0]
            if not v: break
            h = at(base + (v & 0x7fffffff))
            out[base + iat + 4 * k] = d[h + 2:d.index(b'\0', h + 2)].decode('latin-1') if h and not v & 0x80000000 else '#%d' % (v & 0xffff)
            k += 1
        o += 20
    return out
IMPORTS = load_imports(); IMPORT_NAMES = {v.lstrip('_') for v in IMPORTS.values()}
def thunk_api(t):
    """the API name behind a retail address that holds `jmp [IAT slot]`, else None"""
    v = rd32(t)
    if v is None or v & 0xffff != 0x25ff: return None
    return IMPORTS.get(rd32(t + 2))

def known(n):
    # 2026-12-06: what the LINKER binds an extern to is the public of an active swapped object; only a name no swapped object defines is
    # read from the link map (the map's demangled names also join different mangled names) and then from the confident name rows
    if n in DEFS: return set(DEFS[n])
    k = set(); d = demn(n); k |= MBY.get(d, set())
    if not k: k |= TBY.get(d.split('(')[0].strip(), set())
    return k
def name_at(t): return (MAT.get(t) if not MAPLABEL.fullmatch(MAT.get(t, '')) else None) or (TAT.get(t) and TAT[t] + ' (table)') or '?'

def pairs(Arow, Brow):
    """-> {compiled row index: retail row index}: alignment on n0, else n1, else n2 (the first level where every row pairs)"""
    best = {}
    for lv in (4, 5, 6):
        sm = difflib.SequenceMatcher(None, [r[lv] for r in Arow], [r[lv] for r in Brow], autojunk=False)
        p = {}
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            if tag == 'equal':
                for k in range(i2 - i1): p[i1 + k] = j1 + k
        if len(p) > len(best): best = p
        if len(p) == len(Arow) == len(Brow): break
    return best

def judge(fx, site_of, hold, task):
    """fx: [(rel offset, selfrel, kind, name, addend)] of one function -> counters, first wrong text. site_of(rel) -> retail site or None."""
    cnt = collections.Counter(); first = ''
    for rel, selfrel, kind, nm, add in fx:
        if kind == 'seg' and nm not in hold['comm'] and nm not in hold['xt']: cnt['local'] += 1; continue
        if nm.startswith('@$xt$') or nm.startswith('@$xp$'): cnt['xt'] += 1; continue
        if nm in hold['comm']: cnt['comm'] += 1; continue
        s = site_of(rel)
        v = rd32(s) if s is not None else None
        if v is None: cnt['unpaired'] += 1; continue
        t = ((s + 4 + v - add) if selfrel else (v - add)) & 0xffffffff
        TARGETS[nm].add(t)
        k = known(nm)
        api = thunk_api(t)
        if api is not None and nm.lstrip('_') == api.lstrip('_'): cnt['ok'] += 1; continue       # an import thunk to the API of that name
        if api is not None and not k and nm.lstrip('_') in IMPORT_NAMES:
            cnt['wrong'] += 1; first = first or '%s expected its import thunk, retail %#x = thunk to %s' % (nm, t, api); continue
        REACH[nm].setdefault(t, set()).add(tier_file[0]); BYADDR[t].setdefault(nm, set()).add(tier_file[0])
        if len(k) > 1 and nm in DEFS:       # two swapped files define the name: the linker would not bind both
            cnt['wrong'] += 1; first = first or '%s defined by two swapped files (%s): the linker binds one; retail %#x' % (demn(nm), ', '.join('%#x in %s' % (a_, DEFSRC[nm][a_]) for a_ in sorted(k)), t); continue
        sd = seeded(nm) if not k else {}
        if sd and t in sd: cnt['ok'] += 1; cnt['ok_seed'] += 1; continue
        if sd:
            cnt['inconsistent'] += 1; INCON[nm] += 1
            first = first or '%s: our records put it at %s, retail %#x = %s' % (demn(nm), ', '.join('%#x (%s)' % (a_, w) for a_, w in sorted(sd.items())[:3]), t, name_at(t)); continue
        if not k:
            cnt['unknown'] += 1; UNK[nm] += 1; UNKT[nm] = t
            if not selfrel: cnt['unknown_data'] += 1; UNKD[nm] += 1
        elif t in k: cnt['ok'] += 1
        else:
            cnt['wrong'] += 1
            if not first: first = '%s expected %s, retail %#x = %s' % (demn(nm), '/'.join('%#x' % x for x in sorted(k)[:3]), t, name_at(t))
    return cnt, first
TARGETS = collections.defaultdict(set); UNK = collections.Counter(); UNKT = {}; UNKD = collections.Counter(); INCON = collections.Counter()
REACH = collections.defaultdict(dict); BYADDR = collections.defaultdict(dict); tier_file = ['']

def obj_funcs(obj):
    """-> (functions [(symbol, start, end)] of the _TEXT segment, fixups by function, communals, number of fixups outside a public function)"""
    pubs, segs, fix, names = c.parse_omf(obj)
    ts = [si for si, sn in names.items() if sn == '_TEXT']
    lens, _ = obj_externs.layout(obj); comm = set(obj_externs.layout.communals)
    fl = []
    if len(ts) == 1:
        lst = sorted((o, n) for n, (s, o) in pubs.items() if s == ts[0])
        fl = [(n, o, lst[k + 1][0] if k + 1 < len(lst) else len(segs[ts[0]])) for k, (o, n) in enumerate(lst)]
    fxs = [(o, r, k, n, a) for sg, o, r, k, n, a in obj_externs.fixups(obj) if sg == '_TEXT']
    return fl, fxs, comm

def run_funcs(obj, tasks, tier):
    """tasks: [(addr, size, file, symbol-or-None, mode, base)] for one object -> rows"""
    fl, fxs, comm = obj_funcs(obj); hold = {'comm': comm, 'xt': set()}; rows = []
    byname = {n: (o, e) for n, o, e in fl}
    inside = sum(1 for f in fxs if not any(o <= f[0] < e for n, o, e in fl))
    if inside: left['fixups outside a public function'] += inside
    for addr, size, fil, sym, mode, base in tasks:
        if sym not in byname: left['symbol not found in the object (%s)' % tier] += 1; continue
        o, e = byname[sym]; fx = [(f[0] - o,) + f[1:] for f in fxs if o <= f[0] < e]
        if mode == 'direct': site_of = lambda rel, o=o: base + o + rel; unp = 0
        else:
            try:
                p = subprocess.run([PY, '-I', 'scripts/funcdiff.py', obj, sym, '%#x' % addr, str(size), '--json'], capture_output=True, text=True, timeout=120)
                js = json.loads(p.stdout)
            except Exception as e: left['funcdiff failed (%s, %s)' % (tier, type(e).__name__)] += 1; continue
            Ar, Br = js['compiled'], js['retail']; pr = pairs(Ar, Br)
            starts = [r[0] for r in Ar]; rend = [r[0] for r in Br]
            def site_of(rel, Ar=Ar, Br=Br, pr=pr, starts=starts, js=js):
                i = max((k for k, s in enumerate(starts) if s <= rel), default=None)
                if i is None or i not in pr: return None
                j = pr[i]
                la = (starts[i + 1] if i + 1 < len(starts) else js['compiled_size']) - starts[i]
                lb = (Br[j + 1][0] if j + 1 < len(Br) else js['addr'] + js['retail_size']) - Br[j][0]
                return Br[j][0] + rel - starts[i] if la == lb else None
        tier_file[0] = fil
        cnt, first = judge(fx, site_of, hold, tier)
        v = 'WRONG' if cnt['wrong'] else 'INCONSISTENT' if cnt['inconsistent'] else 'OK-WITH-UNKNOWN' if cnt['unknown'] else 'OK'
        rows.append(dict(addr='%#x' % addr, size=size, tier=tier, file=fil, symbol=sym, fixups=len(fx), ok=cnt['ok'], wrong=cnt['wrong'], unknown=cnt['unknown'], unknown_data=cnt['unknown_data'], ok_seed=cnt['ok_seed'], inconsistent=cnt['inconsistent'],
                         local=cnt['local'], xt=cnt['xt'] + cnt['comm'], unpaired=cnt['unpaired'], verdict=v, first_wrong=first))
    return rows

def compile_src(src):
    """-> obj path or None; a timeout is retried once (the other builders compile at the same time)"""
    for _ in range(2):
        try:
            o = c.compile_at(os.path.abspath(src), os.path.abspath(WORK + '/o'), c.SETS['base'] if hasattr(c, 'SETS') else c.BASE)
            if o: return o
            left['compile attempt returned no object (retried once)'] += 1
        except Exception as e: left['compile attempt raised %s (retried once)' % type(e).__name__] += 1
    return None

def find_recon(stem):
    out = []
    for p in glob.glob('recon/**/*.cpp', recursive=True):
        parts = p.split(os.sep)
        if os.path.basename(p)[:-4] == stem and len(parts) >= 3 and parts[-2] == 'code' and parts[1] not in ('notes', 'twins'): out.append(p)
    return out

PLACED = {}
def placed(obj):
    """tu_report rows of one object: {retail addr: (symbol prefix, retail size, verdict)}"""
    if obj in PLACED: return PLACED[obj]
    stem = os.path.basename(obj)[:-4]
    out = subprocess.run([PY, '-I', 'scripts/tu_report.py', os.path.dirname(obj), '--file', stem], capture_output=True, text=True, cwd=ROOT).stdout
    d = {}
    for l in out.splitlines():
        m = re.match(r'^(\S+)\s+([0-9a-f]{5,6})\s+\S+\s+(\d+)\s+(\d+|-)\s+(EXACT|CALLS|DIFF|UNPLACED)\b', l)
        if m: d[int(m.group(2), 16)] = (m.group(1), int(m.group(4)) if m.group(4).isdigit() else int(m.group(3)), m.group(5))
        m = re.match(r'^(\S+)\s+-\s+.*?\s(\d+)\s+0\s+UNPLACED\b', l)         # not placed by bytes (a small function occurs often): by its name in the relink map
        if m:
            fs = full_symbol(obj, m.group(1)); a = MBY.get(demn(fs), set()) if fs else set()
            if len(a) == 1: d[next(iter(a))] = (m.group(1), int(m.group(2)), 'MAPNAME')
    PLACED[obj] = d; return d
def full_symbol(obj, pre):
    pubs = c.parse_omf(obj)[0]
    return pre if pre in pubs else next((n for n in pubs if n.startswith(pre)), None)

def recon_tasks(rowsrc, tier):
    """rowsrc: [(addr, size or None, file stem or path, symbol or None)] of recon files -> rows"""
    by = collections.defaultdict(list)
    for r in rowsrc: by[r[2]].append(r)
    out = []
    for fil, lst in by.items():
        if os.path.exists(fil) and fil.endswith('.cpp'): src = fil
        else:
            cand = find_recon(os.path.basename(fil).rsplit('.', 1)[0] if fil.endswith('.cpp') else fil)
            if not cand: left['recon source missing (%s)' % tier] += len(lst); continue
            src = cand[0]
        obj = compile_src(src)
        if not obj: left['compile failed (%s)' % tier] += len(lst); continue
        pl = placed(obj); tasks = []
        for addr, size, _, sym in lst:
            if addr not in pl or pl[addr][2] == 'UNPLACED': left['not placed by tu_report (%s)' % tier] += 1; continue
            s = sym and (full_symbol(obj, sym)) or full_symbol(obj, pl[addr][0])
            tasks.append((addr, size or pl[addr][1], os.path.basename(src), s, 'diff', 0))
        out += run_funcs(obj, tasks, tier)
    return out

def twin_tasks(rowsrc):
    out = []; by = collections.defaultdict(list)
    for r in rowsrc: by[r[2]].append(r)
    for fil, lst in by.items():
        src = 'recon/twins/%s.cpp' % fil
        if not os.path.exists(src): left['twin source missing'] += len(lst); continue
        os.makedirs(WORK + '/twins/code', exist_ok=True); shutil.copy(src, WORK + '/twins/code/')
        obj = compile_src(WORK + '/twins/code/%s.cpp' % fil)
        if not obj: left['compile failed (twin)'] += len(lst); continue
        fl, _, _ = obj_funcs(obj); tasks = []
        for addr, size, _, sym in lst:
            base = re.split(r'\s+\(', sym)[0].strip()
            cand = [(n, e - o) for n, o, e in fl if demn(n).split('(')[0].strip() == base]
            if not cand:                                             # 2026-12-06: scripts/symfind.py (address comment, table names, bytes) before giving up: 2 twin rows were lost here
                import symfind
                sf, how, _c = symfind.find(obj, addr, base, size, src, placement=False)
                if sf and not how.startswith('guess'): cand = [(sf, size)]
            if not cand: left['twin symbol not found'] += 1; continue
            cand.sort(key=lambda x: abs(x[1] - size))
            tasks.append((addr, size, fil, cand[0][0], 'diff', 0))
        out += run_funcs(obj, tasks, 'second')
    return out

def swapped_rows():
    out = []
    act = SWAPPED[START::EVERY]
    for src, obj, ta, da in act:
        try: fl, _, _ = obj_funcs(obj)
        except Exception as e: left['swapped object unreadable (%s)' % type(e).__name__] += 1; continue
        out += run_funcs(obj, [(ta + o, e - o, os.path.basename(src), n, 'direct', ta) for n, o, e in fl], 'swapped')
    return out

rows = []
if FILE:
    stem = os.path.basename(FILE).rsplit('.', 1)[0]
    src = FILE if os.path.exists(FILE) else (find_recon(FILE) or [None])[0]
    obj = src and compile_src(src)
    if not obj: sys.exit('no source or compile failed: %s' % FILE)
    pl = placed(obj)
    tasks = []
    for a, (pre, sz, vd) in sorted(pl.items()):
        if vd not in ('EXACT', 'CALLS', 'MAPNAME'): left['not EXACT/CALLS (%s)' % vd] += 1; continue
        tasks.append((a, sz, stem, full_symbol(obj, pre), 'diff', 0))
    rows = run_funcs(obj, tasks, 'file')
else:
    if TIER in ('swapped',): rows += swapped_rows()
    if TIER in ('second', 'all'):
        st = list(csv.DictReader(open('tables/second_tier.csv')))
        rows += recon_tasks([(int(r['addr'], 16), int(r['size']), r['file'], r['symbol']) for r in st if r['source'] == 'recon'], 'second')
        rows += twin_tasks([(int(r['addr'], 16), int(r['size']), r['file'], r['symbol']) for r in st if r['source'] == 'twin'])
    if TIER in ('functional', 'all'):
        fu = list(csv.DictReader(open('tables/functional.csv')))
        rows += recon_tasks([(int(r['addr'], 16), None, r['file'], None) for r in fu], 'functional')
    wanted = {'second': 'second', 'functional': 'functional'}
    # 2026-12-06 (verifier's fix): only the full run owns the table; `--tier swapped` (the gate) and the single tiers write beside it in work/
    with open(OUT or ('tables/target_sweep.csv' if TIER == 'all' else 'work/target_sweep_%s.csv' % TIER), 'w', newline='') as fh:
        w = csv.DictWriter(fh, ['addr', 'size', 'tier', 'file', 'symbol', 'fixups', 'ok', 'wrong', 'unknown', 'unknown_data', 'ok_seed', 'inconsistent', 'local', 'xt', 'unpaired', 'verdict', 'first_wrong'], lineterminator='\n')
        w.writeheader(); w.writerows(rows)

tot = collections.Counter()
for tier in sorted({r['tier'] for r in rows}):
    rs = [r for r in rows if r['tier'] == tier]
    print('tier %s: %d functions, %d bytes' % (tier, len(rs), sum(r['size'] for r in rs)))
    for v in ('OK', 'OK-WITH-UNKNOWN', 'INCONSISTENT', 'WRONG'):
        x = [r for r in rs if r['verdict'] == v]
        print('  %-16s %5d functions %7d bytes' % (v, len(x), sum(r['size'] for r in x)))
    s = {k: sum(r[k] for r in rs) for k in ('fixups', 'ok', 'wrong', 'unknown', 'unknown_data', 'ok_seed', 'inconsistent', 'local', 'xt', 'unpaired')}
    nl = s['ok'] + s['wrong'] + s['unknown']
    nl += s['inconsistent']
    print('  fixups %d: ok %d (of which by our records %d), wrong %d, inconsistent %d, unknown %d (%.1f%% of the %d judged; UNKNOWN calls %d, UNKNOWN data %d), local %d, communal+xt %d, unpaired %d'
          % (s['fixups'], s['ok'], s['ok_seed'], s['wrong'], s['inconsistent'], s['unknown'], 100.0 * s['unknown'] / nl if nl else 0, nl, s['unknown'] - s['unknown_data'], s['unknown_data'], s['local'], s['xt'], s['unpaired']))
for r in rows:
    if r['verdict'] in ('WRONG', 'INCONSISTENT'): print('%s %s %s %s %s: %s' % (r['verdict'], r['tier'], r['addr'], r['file'], r['symbol'], r['first_wrong']))
for n, k in UNK.most_common(8): print('unknown name %-50s x%d  retail %#x = %s' % (demn(n)[:50], k, UNKT[n], name_at(UNKT[n])))
# 2026-12-06: consistency over everything reached, with the files: one name at two retail addresses, or two names at one address (a name the
# map confirms at that address is not counted: a function may have several map names)
def fl_(d): return ','.join(sorted(d))[:70]
alias = [n for n in REACH if len(REACH[n]) > 1 and not known(n)]
for n in alias: print('INCONSISTENT name %s reaches %s' % (demn(n), '; '.join('%#x (%s)' % (t, fl_(REACH[n][t])) for t in sorted(REACH[n]))))
ntwo = 0; nlabel = 0
SEEDAT = collections.defaultdict(dict)            # address -> {name: where claimed}, our records (data names only: a name that is no function of the map)
for nm_, d_ in SEED.items():
    for a_, w_ in d_.items():
        if w_ != 'function_names_retail.csv': SEEDAT[a_][nm_] = w_
for t, ns in sorted(BYADDR.items()):
    ns2 = {n: f for n, f in ns.items() if t not in known(n)}
    reached = {demn(n).split('(')[0].strip().lstrip('_') for n in ns}
    claimed = {n: w for n, w in SEEDAT.get(t, {}).items() if n not in reached}
    if t in MAT and MAPLABEL.fullmatch(MAT[t]): nlabel += 1       # 2026-12-06: a compiler-made map label (@C163_0) is no name of ours: ignored and counted
    elif t in MAT and demn(MAT[t]).split('(')[0].strip().lstrip('_') not in reached: claimed[demn(MAT[t])] = 'the relink map'
    if (len(ns) > 1 and ns2) or (ns2 and claimed):
        ntwo += 1; print('INCONSISTENT address %#x (%s) reached by %s%s' % (t, name_at(t), '; '.join('%s (%s)' % (demn(n), fl_(f)) for n, f in sorted(ns.items(), key=lambda x: demn(x[0]))),
              ('; also named there by our records: ' + '; '.join('%s (%s)' % (n, w) for n, w in sorted(claimed.items())[:6])) if claimed else ''))
nunp = sum(r['unpaired'] for r in rows)
if nunp: left['fixups unpaired (compiled and retail instructions of another length, no retail site)'] += nunp
if not rows: left['no function placed or judged (0 rows)'] += 1
tf = collections.Counter()
for r in rows:
    for k in ('fixups', 'ok', 'wrong', 'unknown', 'inconsistent', 'local', 'xt', 'unpaired'): tf[k] += r[k]
sumtxt = ('fixups %d = judged %d (ok %d, wrong %d, inconsistent %d, unknown %d) + local %d + communal/xt %d + unpaired %d (sum %d); map labels ignored (reached addresses the map names only by a label): %d'
      % (tf['fixups'], tf['ok'] + tf['wrong'] + tf['inconsistent'] + tf['unknown'], tf['ok'], tf['wrong'], tf['inconsistent'], tf['unknown'], tf['local'], tf['xt'], tf['unpaired'],
         tf['ok'] + tf['wrong'] + tf['inconsistent'] + tf['unknown'] + tf['local'] + tf['xt'] + tf['unpaired'], nlabel))
print(sumtxt + '; left out: %s; names with several targets and no known address: %d; addresses reached by several names: %d; map %s (%d names), %s'
      % ('; '.join('%s %d' % (k, v) for k, v in sorted(left.items())) or 'nothing', len(alias), ntwo,
         time.strftime('%Y-%m-%d %H:%M', time.localtime(os.path.getmtime(MAP))) if os.path.exists(MAP) else 'missing', len(MBY),
         ('%d rows of ' % len(rows)) + 'fixups LOCAL/communal/xt are counted per tier above, not judged'))

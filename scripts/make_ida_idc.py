#!/usr/bin/env python3
"""Generate an IDC script (IDA Free has no IDAPython) that applies this project's current results
to the owner's Starsiege_1004 database. It supersedes the IDC converted from
make_ida_apply_script.py's output, and can update a database that already ran that older script.

usage: python3 -I make_ida_idc.py <outdir> <out.idc> [<previous.idc>]

What it applies (all names are reconstructions/guesses unless the method is "verified"):
  * function names at confidence >= 70 (>= 50 for hand-decoded code-analysis names). A function is renamed if IDA still calls it sub_XXXXXX,
    or if its current name is the one a previous [SS-map] script gave it (read from
    <previous.idc>), so improved guesses replace older ones. Names the user typed are never touched.
  * one [SS-map] function comment: method, confidence, source class/file, flags, the behaviour
    notes from code_analysis_names.csv / script_callbacks.csv / definition_ctors.csv, the
    definition fields the function reads, the processEvent cases it handles, and the matching
    addresses in retail 1.000 and in 1.003. An existing [SS-map] comment is replaced; text the
    user wrote before it is kept.
  * console-command switch-case labels, SimTag instruction comments, DatPlugin field comments,
    and the functions the original IDA list was missing.
  * local types (parse_decls): enums for SimEvent types, network class ids, component type bits
    and AI maneuver ids; structs for the decoded save-game pilot/inventory records and the
    engine state block. Field names are interpretations, not original identifiers.
"""
import sys, os, csv, re, collections

od, out = sys.argv[1], sys.argv[2]
prev = sys.argv[3] if len(sys.argv) > 3 else None
R = lambda f: list(csv.DictReader(open(os.path.join(od, f), encoding='latin-1'))) if os.path.exists(os.path.join(od, f)) else []
MIN_CONF = 70
MIN_CONF_HAND = 50   # code-analysis (hand-decoded behaviour) names are applied from this confidence; the comment keeps the real number

TRANS = {'→': '->', '←': '<-', '×': 'x', '·': '*', '–': '-', '—': '-', '≥': '>=', '≤': '<=', '°': ' deg',
         '…': '...', '‘': "'", '’': "'", '“': '"', '”': '"', '≈': '~', '−': '-', '²': '^2', '½': '1/2'}
def esc(s):
    s = ''.join(TRANS.get(c, c) if ord(c) > 126 else c for c in s)
    s = ''.join(c if 32 <= ord(c) < 127 else ' ' for c in s)
    return s.replace('\\', '\\\\').replace('"', '\\"')

def ida_name(n):
    n = n.replace('~', 'dtor_').replace('::', '__')
    return re.sub(r'[^A-Za-z0-9_@$?]', '_', n)

def h(x): return int(x, 16)

# ---------- gather per-function notes ----------
notes = collections.defaultdict(list)
for r in R('code_analysis_names.csv'):
    if r['evidence']: notes[h(r['addr'])].append(r['evidence'])
for r in R('script_callbacks.csv'):
    notes[h(r['addr'])].append(r['evidence'])
for r in R('definition_ctors.csv'):
    notes[h(r['addr'])].append(f"constructor used by {r['used_by_commands']}")
reads = collections.defaultdict(set)
for r in R('definition_reads.csv'):
    lab = r['herc_label'] or r['tank_label'] or r['flyer_label'] or ''
    reads[h(r['func'])].add(f"{r['offset']}{'(' + lab + ')' if lab and lab != '?' else ''}")
for a, s in reads.items():
    notes[a].append('reads vehicle definition ' + ', '.join(sorted(s)[:8]) + (' ...' if len(s) > 8 else ''))
handles = collections.defaultdict(list)
for r in R('event_dispatch.csv'):
    m = re.match(r'(0x[0-9a-f]+)', r['first_call'] or '')
    if m: handles[h(m.group(1))].append(f"{r['class']}::processEvent case {r['event_class']}")
for a, s in handles.items():
    notes[a].append('called from ' + '; '.join(sorted(set(s))[:4]))
xb = collections.defaultdict(list)
for f, tag in (('crossbuild_1004_1000.csv', 'retail 1.000'), ('crossbuild_1004_1003.csv', '1.003')):
    for r in R(f):
        try: xb[h(r['addr_A'])].append(f"{tag} {r['addr_B']}")
        except (KeyError, ValueError): pass

def note_for(a, base):
    t = base
    extra = [n for n in dict.fromkeys(notes.get(a, [])) if n not in t]
    if extra: t += ' | ' + ' | '.join(extra)
    if len(t) > 900: t = t[:900] + ' ...'
    if xb.get(a): t += ' | same function in ' + ', '.join(xb[a])
    return t

# ---------- previous script's names ----------
old = {}
if prev and os.path.exists(prev):
    for m in re.finditer(r'ss_ren\((0x[0-9a-f]+), "([^"]*)"', open(prev, encoding='latin-1').read()):
        old[h(m.group(1))] = m.group(2)

# ---------- statements ----------
stmts = []
missing = {0x4744f8, 0x4a1c18, 0x4f4fd8, 0x57a9d0, 0x57ab44, 0x57add4, 0x5c6808, 0x5d9104,
           0x62a984, 0x63d4b0, 0x64d81c, 0x65bdb4, 0x6653f8, 0x667884, 0x690910}
missing |= {h(r['addr']) for r in R('missing_functions.csv')}
for a in sorted(missing):
    stmts.append(f'ss_mk({a:#x});')
nren = nhigh = ncmt = 0
for r in R('function_names_master.csv'):
    a = h(r['addr']); c = int(r['confidence']); m = r['method']
    base = f"[SS-map] {m} conf={c}"
    if r['file_or_class']: base += f" src={r['file_or_class']}"
    if r['flags']: base += f" | {r['flags']}"
    note = esc(note_for(a, base))
    if (r['list_name'].startswith('sub_') or r['list_name'] == '') and r['best_name'] and m != 'verified':
        eff = c if not (m == 'code-analysis' and c >= MIN_CONF_HAND) else max(c, MIN_CONF)   # hand-analysed names rename from 50
        stmts.append(f'n = n + ss_ren({a:#x}, "{esc(ida_name(r["best_name"]))}", {eff}, "{esc(old.get(a, ""))}", "{note}");')
        nren += 1; nhigh += eff >= MIN_CONF
    else:
        stmts.append(f'ss_cmt({a:#x}, "{note}");'); ncmt += 1
for r in R('command_handlers.csv'):
    if r['status'] == 'case':
        nm = ida_name(f"cmd_{r['plugin'].split('::')[-1]}__{r['command']}")
        t = f"[SS-map] console command '{r['command']}' (id {r['command_id']}) of {r['plugin']}"
        if r['case_shared_with']: t += f"; same case as {r['case_shared_with']}"
        stmts.append(f'ss_case({h(r["case_addr"]):#x}, "{esc(nm)}", "{esc(t)}");')
for r in R('tag_refs.csv'):
    stmts.append(f'ss_tag({h(r["insn"]):#x}, "tag {esc(r["tag"])} ({h(r["id_hex"])})");')
df = collections.defaultdict(list)
for r in R('definition_fields.csv'):
    lab = r['column_name'] or (f"argv{r['argv_index']}" if r['argv_index'] else 'computed')
    df[h(r['case_addr'])].append(f"[{r['base']}]+{r['offset']}={lab}:{r['store_type']}")
for a, v in sorted(df.items()):
    stmts.append(f'ss_cmt({a:#x}, "{esc("[SS-map] writes " + "; ".join(v))}");')

# ---------- local types ----------
def enum(name, items, comment):
    body = ',\n'.join(f'  {k} = {v:#x}' for k, v in items)
    return f'/* {comment} */\nenum {name} {{\n{body}\n}};\n'
types = []
ev = [(re.sub(r'\W', '_', r['class']).upper().strip('_'), h(r['type_hex'])) for r in R('event_types.csv')]
seen = set(); ev = [(f'SSEV_{k}', v) for k, v in ev if not (k in seen or seen.add(k))]
if ev: types.append(enum('SS_EventType', ev, 'SimEvent type ids (event_types.csv)'))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
try:
    from ssnet import NET_CLASS_IDS
    types.append(enum('SS_NetClassId', [(f'SSNC_{re.sub(r"\\W", "_", v).upper()}', k) for k, v in sorted(NET_CLASS_IDS.items())],
                      'ghost/persist class ids taken by Persistent::create (registration +0x94)'))
except ImportError:
    pass
comp = [('ARMOR', 0x1), ('ENGINE', 0x4), ('SHIELD', 0x8), ('REACTOR', 0x10), ('COMPUTER', 0x20), ('CLOAK', 0x40),
        ('ECM', 0x80), ('THERMAL_DIFFUSER', 0x100), ('SENSORS', 0x200), ('LASER_TARGETING', 0x800),
        ('NANO_REPAIR', 0x1000), ('SHIELD_MODULATOR', 0x2000), ('BATTERY', 0x4000), ('CAPACITOR', 0x8000),
        ('TURBINE_BOOST', 0x10000), ('FIELD_STABILIZER', 0x20000), ('ROCKET_BOOSTER', 0x40000),
        ('SHIELD_AMPLIFIER', 0x80000), ('SHIELD_CAPACITOR', 0x100000), ('LIFE_SUPPORT', 0x200000),
        ('AGRAV_GENERATOR', 0x400000), ('ELECTRO_HULL', 0x800000), ('AMMO_PACK', 0x1000000)]
types.append(enum('SS_ComponentType', [('SSCT_' + k, v) for k, v in comp],
                  'component type bits: table 0x6DA77C, vehicle installed mask +0x714 (COMPONENTS.md)'))
types.append(enum('SS_AIManeuver', [('SSMV_STRAIGHT_IN', 1), ('SSMV_SNIPE', 2), ('SSMV_RAM', 3), ('SSMV_STRAFE', 4),
                                    ('SSMV_FLANK', 5), ('SSMV_CIRCLE', 6), ('SSMV_FORMATION', 7)],
                  'AI maneuver ids, pilot +0xE4 (AI_BAYES_NETS.md)'))
types.append('''/* SaveGame::Pilot as written by 0x5592E8 (SAVEGAME_FORMAT.md); names are interpretations */
struct SS_SavePilot {
  char _pad0[0x0C];
  unsigned int id;              /* +0x0C */
  unsigned char inRoster;       /* +0x10 */
  char _pad11[3];
  unsigned int u14;             /* +0x14 */
  unsigned int u18;             /* +0x18 */
  char *face;                   /* +0x1C */
  char *name;                   /* +0x20 */
  char *s24;
  char *s28;
  char *s2C;
  unsigned char b30;
  unsigned char b31;
  char _pad32[2];
  char *extra[46];              /* +0x34.. (first at +0x34, 45 more from +0x3C) */
  char _padEC[4];
  float skill;                  /* +0xF0: scripted Pilot fields, registered in 0x554998 */
  float accuracy;
  float aggressiveness;
  float activateDist;
  float deactivateBuff;
  float targetFreq;
  float trackFreq;
  float fireFreq;
  float LOSFreq;
  float orderFreq;              /* +0x114 */
  char *strings[8];             /* +0x118..+0x134 */
};
/* SaveGame::Inventory, RTTI size 0x1530 */
struct SS_SaveInventory {
  char dataBlockHeader[0x10];
  unsigned int vehicleStock[256];      /* +0x10, by vehicle id */
  unsigned int itemStock[1024];        /* +0x410, by component/weapon id */
  unsigned char u1410[256];
  unsigned char pilotAvailable[32];    /* +0x1510, by pilot id */
};
/* EngineState, vehicle +0x374 (COMPONENTS.md) */
struct SS_EngineState {
  void *engineDef;              /* newEngine: Vel_Rating +0xBC, Accel_Rating +0xC0 */
  float topSpeed;
  float invTopSpeed;
  float accel;
  float accel2;
  float turnFactor;             /* Accel_Rating / (100 * mass) */
  unsigned char massSet;
  char _pad19[3];
  float mass;
  void *vehicleDef;
  void *damagePart;
  float invPartMaxHealth;
};
''')
decls = '\n'.join(types)

# ---------- write ----------
PER = 400
parts = [stmts[i:i + PER] for i in range(0, len(stmts), PER)]
with open(out, 'w', encoding='ascii') as fh:
    fh.write('''// Generated by the Starsiege reverse-engineering project (claude/scripts/make_ida_idc.py).
// For IDA Free (IDC only). File > Script file... (Alt+F7), pick this file. Back up the .i64 first.
// Every name not marked "verified" in its [SS-map] comment is a GUESS with a confidence number.
// Names and types are reconstructions from the binary, not the original source.
// Safe to re-run: names you typed yourself are never changed; [SS-map] comments are replaced.
#include <idc.idc>
static ss_cmt(ea, text) { auto old, f, i, keep;
  f = get_func_attr(ea, FUNCATTR_START);
  if (f == ea) old = get_func_cmt(ea, 0); else old = get_cmt(ea, 0);
  keep = old; i = strstr(old, "[SS-map]");
  if (i == 0) keep = "";
  else if (i > 0) { keep = substr(old, 0, i); if (substr(keep, strlen(keep) - 1, -1) == "\\n") keep = substr(keep, 0, strlen(keep) - 1); }
  if (keep != "") text = keep + "\\n" + text;
  if (f == ea) set_func_cmt(ea, text, 0); else set_cmt(ea, text, 0); }
static ss_unique(name) { auto n, i; n = name; i = 1;
  while (get_name_ea_simple(n) != BADADDR) { n = sprintf("%s_%d", name, i); i++; } return n; }
static ss_mk(ea) { if (get_func_attr(ea, FUNCATTR_START) == BADADDR) {
  if (add_func(ea, BADADDR)) ss_cmt(ea, "[SS-map] function missing from the original IDA list (call or vtable target)"); } }
static ss_ren(ea, name, conf, oldname, note) { auto cur, ok;
  if (get_func_attr(ea, FUNCATTR_START) != ea) add_func(ea, BADADDR);
  if (get_func_attr(ea, FUNCATTR_START) != ea) { msg("[SS-map] not a function start in this database: %a %s\\n", ea, name); return 0; }
  ss_cmt(ea, note);
  if (conf < ''' + str(MIN_CONF) + ''') return 0;
  cur = get_func_name(ea);
  if (cur == name) return 0;
  ok = substr(cur, 0, 4) == "sub_";
  if (!ok && oldname != "") { if (cur == oldname || strstr(cur, oldname + "_") == 0) ok = 1; }
  if (!ok) return 0;
  return set_name(ea, ss_unique(name), SN_NOWARN|SN_NOCHECK); }
static ss_case(ea, name, note) { auto cur; cur = get_name(ea, 0);
  if (cur == "" || substr(cur, 0, 4) == "loc_" || substr(cur, 0, 4) == "def_") set_name(ea, ss_unique(name), SN_NOWARN|SN_NOCHECK|SN_LOCAL);
  ss_cmt(ea, note); }
static ss_tag(ea, text) { if (get_cmt(ea, 0) == "") set_cmt(ea, text, 0); }
''')
    for k, p in enumerate(parts):
        fh.write(f'static ss_part{k}() {{ auto n; n = 0;\n')
        for s in p: fh.write('  ' + s + '\n')
        fh.write('  return n; }\n')
    fh.write('static ss_types() { auto e;\n  e = parse_decls("' + esc(decls).replace('\n', '\\n') + '", 0);\n'
             '  if (e != 0) msg("[SS-map] %d errors adding local types (see Output)\\n", e); else msg("[SS-map] local types added\\n"); }\n')
    fh.write('static main() { auto n; n = 0; msg("[SS-map] applying...\\n");\n')
    for k in range(len(parts)):
        fh.write(f'  n = n + ss_part{k}(); msg("[SS-map] part {k + 1}/{len(parts)} done\\n");\n')
    fh.write('  ss_types();\n  msg("[SS-map] done: %d functions renamed\\n", n);\n'
             '  warning("Starsiege names applied: %d functions renamed. See the Output window.", n); }\n')
print(f'renames {nren} (>= {MIN_CONF}: {nhigh}), comment-only {ncmt}, old names known {len(old)}, '
      f'statements {len(stmts)}, parts {len(parts)}, types {len(types)}')

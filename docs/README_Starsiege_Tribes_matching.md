# Starsiege ↔ Tribes (Darkstar) function mapping — README

Status as of 2026-11-16 evening; 4,405 `sub_` functions have a proposed name (§18–32 added: 1.003 cross-build, AI nets, IDA/Ghidra, AI inference, orders, recordings, Vehicle virtuals, saved games, multiplayer loadouts, AI evidence and retreat, definition fields in use, components and engine, community scripting docs, retail and pre-release builds, the build ladder and the ghost section, what the test builds reveal, the Aug 1998 documents). **New here? Start with `HANDOFF.md`** (rebuild steps, cheat sheet, prioritised open problems). This replaces the README from the earlier session, which was not in
this project. The old `matches.csv`, `class_summary.csv` and scripts are not here either; the
work below was redone from the inputs and supersedes them.

All names in this project are **reconstructions** (names, structure, behaviour) inferred from
the binary and from the Tribes source. They are not recovered source code. Anything not
marked `verified` is a guess with a confidence number.

## Inputs

| Input | Where | Notes |
|---|---|---|
| `Starsiege_1004.exe` | project file | community-patched build, see below |
| `Starsiege_sourceAddresses.html` | chat upload (not a project file) | IDA function list exported via OpenOffice; 15,193 rows |
| `Starsiege_sourceAddresses.i64` | chat upload (not a project file) | the IDA 7+ database behind the list (SHA-256 `8f3a8779…356df`); read without IDA by `scripts/read_i64.py` |
| Tribes source | github.com/AltimorTASDK/TribesRebirth @ `1105fd0890c19c13f816b91e51b9cf0658ffc63c` | read for analysis only. It is still copyrighted, so nothing derived verbatim from it (string or function indexes) is stored here |

Tools used: Python 3 stdlib plus GNU `objdump` (PE/i386 support). **Not available and not
installed:** `pefile`, `capstone`, `lief`, `r2pipe`, `angr` (the session had no package
installs). Everything below works without them.

## 1. The patched exe

- SHA-256 `59f6d94e38d3e8a98598bea2714aec06127aa253635613d1001dcd18a69b2e37`, 3,615,232 bytes
- PE32 GUI, i386, Borland linker (TLINK 2.25 header), timestamp **2023-01-12**, so the
  header was rewritten or relinked by the patch. Image base 0x400000, entry 0x401000.
- Sections: `.text` 0x401000–0x6D6600, `.data` 0x6D7000 (0x6EA00 raw), `.tls`, `.rdata`,
  `.idata`, `.edata`, `.rsrc`, `.reloc` (77,254 HIGHLOW relocations). No extra patch section.
- Imports: ADVAPI32 (8), KERNEL32 (99), WSOCK32 (25), COMCTL32 (11), COMDLG32 (2), GDI32 (27),
  SHELL32 (1), USER32 (125), WINMM (12), DSOUND (1), OLE32 (3).
- Exports (8): Borland debugger hooks plus `_m_Point3F_len`, `_m_Point3F_lenf`, `_m_Point3F_normalizef`.
- No VERSIONINFO resource. Resources include dialogs for the TED terrain editor, BayWatch
  (Bayesian network editor) and the LSTest landscape tester, which are linked into the game.
- Calling convention seen everywhere: Borland `__fastcall` (args in eax, edx, ecx).

### Does the function list fit this exe? Yes (verified)
- Last list entry `0x6D6424` is the final import thunk (`jmp [IAT]`) in this exe as well.
- Linear disassembly desynchronises on Borland RTTI records stored inside `.text`. After the
  bytes outside listed functions are blanked (in an analysis copy only), **15,193 of 15,193**
  list starts decode on instruction boundaries, and 12,659 also appear independently as call
  targets, data pointers or prologues.
- Sampled starts are real entries (preceded by ret, jmp or padding).
- 15 call targets fall in gaps the list does not cover. These are **functions missing from the
  list**: 0x4744f8 0x4a1c18 0x4f4fd8 0x57a9d0 0x57ab44 0x57add4 0x5c6808 0x5d9104 0x62a984
  0x63d4b0 0x64d81c 0x65bdb4 0x6653f8 0x667884 0x690910.
- List Start, Length and Locals cells are **all hex**, even where the spreadsheet stripped
  zeros (e.g. `46` means 0x46). Checked against next-function starts: gaps are 0–3 bytes of padding.

## 2. Verifying the named functions (`verified_matches.csv`)

The 2,620 `Class__method` list names map to 2,574 Tribes functions with the same qualified
name (46 have none). For each one the binary was compared with the Tribes body:

- **calls**: share of the source body's calls (to functions that exist out-of-line) that the
  binary also calls by name. Calls to unnamed `sub_` functions and indirect (virtual) calls
  count as unverifiable, not as evidence against.
- **strings**: share of the source's string literals found in the binary function.
  `AssertFatal`, `AssertWarn` and similar messages are excluded, because they are compiled out
  of this release build (0 of 1,920 survive). `AssertISV` text does survive.
- **extra_strings**: binary strings with no source counterpart (a sign of a Starsiege change).
- **consts**: distinctive integer constants (≥0x100, array sizes excluded).
- **vtable**: whether the function sits in the vtable of the named class or a relative (from RTTI).
- **bytes_per_line**: size against source lines; outliers suggest inlining or change.

Results:

| Band | Count |
|---|---|
| high (≥70) | 1,071 |
| medium (50–69) | 718 |
| name only (no comparable evidence, conf 50) | 678 |
| low (<50) | 107 |
| flagged as possibly changed by Starsiege (`changed_flags`) | 108 |

Independent check: for 158 functions where string literals alone point to one Tribes
function, the list name agrees in 150 cases (95%).

### Errors found in the IDA list
- **`inspectRead`/`inspectWrite` swapped** for `SimSet`, `SimNetObject` (`Parent__…`),
  `SimTerrain` and `SimGui::Control`. Proof: Tribes declares `inspectRead` first (slot 11), and
  the function the list calls `SimSet__inspectWrite` calls `SimObject__inspectRead`.
- **`Parent__*` names** are not real classes (`Parent` is a typedef in Darkstar).
- `IntUnaryExprNode`/`FloatUnaryExprNode` eval methods look cross-labelled. `InspectWindow`
  slot 7 is the destructor, not `init`. `SimInputDevice` slot 9 is `processQuery`. Some
  vtable slots carry IDA library names (`__pure_error_`, `___CRTL_VCL…`). The three
  `SimTreeView` disagreements need a manual look (they may be my error).
- All of these are flagged in `function_names_master.csv`.

## 3. Names for `sub_` functions (`function_names_master.csv`)

**The overlap problem is fixed.** The earlier attempt bracketed each Tribes file by the
min/max address of all its matches, and stray matches stretched the ranges across each other.
Now no file gets a range. Only the gap between two *consecutive* anchors in address order is
used:

1. same file, increasing source line, gap contains only `sub_` functions: the gap belongs to
   that file. If the number of unmatched source functions between the two anchor lines equals
   the number of gap functions, they are assigned in order (**ordered-fit**). Otherwise the
   result is **file-only**, with candidates listed.
2. different files: a **file-boundary**, with the tail and head candidates listed (low confidence).

The layout assumption holds: 95.6% of consecutive same-file anchors increase in source line,
and 123 of 135 files form one contiguous run.

Backtests (hide known names, predict them from layout):

| test | trials | exact name |
|---|---|---|
| leave-one-out | 776 | 99.6% |
| random 30% hidden, gap 1 | 671 | 99.6% |
| random 30% hidden, gap 2–3 | 313 | 99.0% |
| random 30% hidden, gap 4+ | 29 | 100% |

The file-only file attribution was right 119/119. Confidences are set lower (75–80) than the
backtest because hidden names may be easier cases than the real `sub_`s.

**RTTI vtable naming** (new, see §4): if class C's slot *i* replaces an ancestor slot whose
function has a known name, the function is `C::<name>` (**vtable-override**). The name comes
from the root-most ancestor, because the list has the swaps above. Backtest on overrides that
already carry list names: 436/457 (95.4%) method names agree. The rest are mostly list errors.
Layout and vtable naming agree on all 48 functions both of them name.

| method | functions | confidence |
|---|---|---|
| verified (list name checked) | 2,574 | per row |
| vtable-override | 1,357 | 80 |
| vtable-slot (`C::vfunc_N`, class known, method unknown) | 2,454 | 70 (class) |
| ordered-fit | 216 | 75–80 |
| string-anchor | 189 | 65–80 |
| file-only | 191 | 80 for the file |
| file-boundary | 837 | 25 |
| unverified list name (no Tribes counterpart) | 46 | 30 |

So **4,158 of 11,159** `sub_` functions now have a proposed name, and 5,186 have at least a
class or file attribution. All of these are guesses.

## 4. Borland RTTI recovered (`rtti_classes.csv`, `ctor_dtor_candidates.csv`)

Layout observed in this binary (Borland C++ 5.x):
- type descriptor (`tpid`) in `.text`: +0 size, +4 flags, +6 name offset, +16 base-list offset.
  Base list entries are {tpid*, offset, flags}, terminated by 0.
- vtable in `.data`: `[tpid*][0][0][vfunc0]…`. Constructors store `&vfunc0` (checked:
  `SimTrigger` ctor at 0x6941ca stores 0x73d290).

1,341 named types (796 non-template), 966 classes with vtables (22,693 slots). Inheritance
and object sizes come straight from the binary. Example: `Herc` (3,360 bytes) → `Vehicle`
(2,864) → `SimMovement` → `SimContainer` → `SimNetObject` → `SimObject`.

Common Darkstar slots: 0 read, 1 write, 7 virtual destructor, 8 processEvent,
9 processQuery, 10 processArguments, 11 inspectRead, 12 inspectWrite, 13 onAdd.
Plugins: slot 3 = init.

1,055 functions store a class's vtable into an object, so they are its constructors or destructors.

## 5. Starsiege-only code (`starsiege_only_classes.csv`, `console_commands.csv`, notes doc)

307 RTTI classes have no declaration in this Tribes tree. Note that the tree also lacks Tribes'
own gameplay classes (Player, Turret, Projectile), so "not in the tree" does not always mean
"written for Starsiege". Details are in `STARSIEGE_ONLY_NOTES.md`.

Console command registrations follow one pattern: `edx` = id, `ecx` = name,
`call 0x5E6DB8`. This gives 652 registrations in 27 plugin `init` functions, with id → name.

## 6. The IDA database and command handlers (`command_handlers.csv`)

`scripts/read_i64.py` reads the `.i64` without IDA. It unpacks the zlib sections and walks
the ID0 "B-tree v2" (8 KB pages, prefix-compressed leaf keys, netnode keys
`'.' + ea(8, big-endian) + tag [+ index]`). All 1,040,037 records decode.
- Function names in the `.i64` agree with the HTML list. The HTML has demangled forms; the
  `.i64` has 285 Borland-mangled ones. The same 11,159 functions are `sub_`, so the HTML lost nothing.
- New information: 10,199 data and string labels, and IDA's resolved switch tables
  (2,264 `jumptable XXXXXXXX case N` comments). The other comments are IDA's automatic
  argument-name comments; there are no hand-written analysis notes.

**Command handlers (next step 1, done).** For each plugin, vtable slot 3 (init) registers
commands and slot 0 is the console callback. Matching registration ids to the callback's
switch cases maps **610 of 621** plugin commands to the code that handles them. The 11
unmatched commands belong to four tiny plugins (`DatabasePlugin`, `ESFPlugin`,
`ShellOpenPlugin`, `SimGuiConsolePlugin`) that use compare chains instead of a jump table.
`SimGame::init`'s 30 commands are registered outside any plugin vtable, so they are not mapped yet.
Check: in 307 of the 480 cases that reference strings, the strings name the command itself.
The ones sampled from the rest are consistent with it (e.g. `hercPos` checks
"must do newHerc first"; `dronePos` reuses the Tank message, so drones appear to share Tank code).

**Applying everything in IDA.** `scripts/make_ida_apply_script.py` generates
`apply_starsiege_names_ida.py`, an IDAPython script for IDA 7.x–9.x. It is not stored in the
project because of its size (1.2 MB); regenerate it, or use the copy sent in chat. It:
- renames only functions still called `sub_*`, and only at or above `MIN_CONF` (default 70:
  4,073 of the 4,158 proposals), using the list's `Class__method` style (`~` becomes `dtor_`);
- comments every touched function with `[SS-map] method conf=… src=… | flags`, and comments
  (never renames) functions whose list name looks wrong;
- labels 610 switch cases `cmd_<Plugin>__<command>` and creates the 15 missing functions.

It is safe to re-run. It has been syntax-checked but not run inside IDA (IDA is not available
here). Back up the `.i64` first.

## 7. Game scripts: tags and definition layouts (`definition_layouts.md`, `tag_refs.csv`)

Input: the user's `scripts.vol` (SHA-256 `a7e28460…2abb`, a chat upload, not stored here).
`scripts/extract_vol.py` unpacks Darkstar PVOL volumes: `VBLK` data blocks, a `vols` name
table and a `voli` index of 17-byte entries. All 149 files are stored uncompressed and are `.cs` scripts.
The scripts themselves are game data and are not copied into the project; only derived facts are.

**SimTags.** The `*.strings.cs` files define 6,388 tags (`NAME = <decimal id>, "text";`).
`scripts/tag_refs.py` finds 3,572 instructions in 840 functions that use a tag id as an
immediate. Example: `0x102CBA` in `IRCClient::onJoinServer` is `IDIRC_JOIN_IP_MESSAGE`, the
same tag the Tribes source uses there. The most-used families are IDSTR (UI text), IDITG
(inspector), IDFNT (fonts), IDDLG (dialogs), IDIRC, IDVCZ, IDBMP and IDACTION.

**Definition layouts.** Each `DatPlugin` command case parses `argv[k]` (`[ebx+4k]`) with
`_atof` or `_atol` and stores the result at an offset of the object being defined. The
plugin keeps the current object pointers at fixed slots:

| pointer | object |
|---|---|
| `esi+0x18` | HercDefinition |
| `esi+0x1C` | TankDefinition (drones use it too) |
| `esi+0x20` | FlyerDefinition |
| `esi+0x0C` | current weapon definition |
| `esi+0x3C` | current MountableDefinition (all `*Info1`/`*Info2` commands) |

Field labels come from the column comments in the `dat*.cs` files, including tab-separated
headers with multi-word names. Prose comments are rejected as headers.
`scripts/recover_definition_layouts.py` now recovers **445 field stores from 85 commands, 343 labelled**.
Two fixes raised this from 194/56:
- Each case is disassembled from its own start (`out/datplugin_cases.asm`). The linear listing
  lost sync on the jump tables Borland inlines in the dispatcher.
- Object pointers returned by helper calls and kept in stack locals are now tracked.

Check: the last recovered field ends exactly at the RTTI object size for HercDefinition
(0x1A8) and FlyerDefinition (0x244), and fits within TankDefinition and MountableDefinition.

Findings:
- All six projectile kinds (bullet, missile, energy, beam, mine, bomb) are written through one
  object looked up by id (0x4129F4). They share common-field offsets (Damage +0x120,
  Blast +0x140, Concussion/Elec/Therm/Spec % +0x144..0x150, pass-through/effect +0x154..0x160),
  so there is a common projectile-data base.
- The 14 component commands (`newArmor`, `newEngine`, …) each call their class's
  **constructor**. Each stores the MountableDefinition vtable, then its own
  (`definition_ctors.csv`; e.g. 0x40EE0C = `ArmorDefinition::ArmorDefinition`). These are
  added to the master table at conf 90.

The loose patched scripts were used for labels where present. Their data changes are in `PATCH_SCRIPT_CHANGES.md`.

## 8. More volumes: saved-object tags and TED commands (`persist_classes.csv`, `ted_commands.csv`)

Inputs (chat uploads, not stored here): `darkstar.vol`, `editor.vol`, `guitoolbar.vol`,
`shell.vol`, `ted.vol` and `gameobjects.vol`. They hold 4,569 files, all uncompressed: mostly
bitmaps, `.dts` shapes, `.dis`/`.dig`/`.dil` interiors, `.dml` material lists, `.pft` fonts,
plus 41 `.gui`/`.dlg` screens, 9 `.ai` Bayesian nets (`BNET`, the files the vehicle AI
commands load), 3 binary `.dat` tables (debris, explosion, fire) and 41 scripts.

**Persistent class registrations.** Each class's static registration object gets
`vtable = Persistent::TaggedClass<X>` and its id at `+0x90` (pattern at 0x4079F8).
`scripts/persist_tags.py` recovers 295 registrations:
- 223 use a four-character tag (`'SGct'` = `SimGui::Control`, matching the Tribes source);
- 56 use numeric ids (mostly net events, e.g. `ChatDispatcher` = 646);
- 16 use `'PERS'`, meaning the file names the class (`TS::Shape`, `TS::MaterialList`, `ITRLighting`, …).

98 tags and 4 named classes occur in the game's files. The Starsiege-only GUI classes have
`ES…` tags (`ESbt` `GuiButton`, `EStw` `GuiTitleWin`, `ESpc` `GuiPaletteCtrl`, …). Each row
also gives the class's `read()` function (vtable slot 0) and example files, so a class's
loader can be checked against real saved data.

**TED commands.** `TedPlugin::init` (0x6794A4, string anchor) does not use the common
registration call. It calls a helper at 0x67A284 with the name in `edx`, the failure message
in `ecx`, the usage text pushed, and a Borland member-function pointer whose first dword is the
handler. `scripts/extract_ted_commands.py` gets all 84 commands with direct handler addresses
(e.g. `initTed` → 0x67A7A4). These are added to the master table as method `registration`
(conf 90). The `ted.vol` scripts are for the older standalone TED tool (`if test …` syntax,
`Ted::*` names). None of their 65 command names match the binary's TED commands.

## 9. Multiplayer map volumes: terrain format check, missing functions, sibling naming

Inputs (chat uploads, not stored here): 20 `*.ted.vol` maps (DM_*, CTF_*, WAR_*,
Starsiege_Football). They use the older `' VOL'` volume header, which `extract_vol.py` now
handles: same 17-byte index, with an empty name/index pair before the real one. Each map
holds only terrain: one `.dtf` (`GFIL` = GridFile) and 32 `.dtb` (`GBLK` = GridBlock).
There are no `.mis` files; those live elsewhere.

**Terrain format is the Tribes format.** Files carry GridFile version 1 and GridBlock version 5.
The binary's `GridFile::version` (0x5F33A0) returns 1 and `GridBlock::version` (0x5EB20C)
returns 5, the same values as the Tribes source. Both tags register the same classes.
So Starsiege's terrain persistence matches Tribes' at least at the format level.

**More missing functions.** 24 vtable entries point at small functions the IDA list lacks
(e.g. 0x5EB20C, `mov eax,5; ret`). With the 15 gap call targets that makes 37 in
`missing_functions.csv`. The IDA script creates and names them.

**Sibling-vote vtable naming.** An unnamed override of slot *i* takes the method name that the
other overriders of the same ancestor slot carry in the list, if at least 2 are named and at
least 80% agree. Backtest (hide each named override, predict it from its siblings): 462/476
correct (97.1%). This names 522 slots, 263 of them new in the master table
(method `vtable-sibling`, conf 75), e.g. 0x5EB20C = `GridBlock::version`.

## 10. Mission files (`mission_classes.csv`)

Inputs (chat uploads, not stored here): `dm_city_on_the_edge.mis`, `ctf_circular_logic.mis`,
`war_martian_standoff.mis`. `scripts/parse_mission.py` parses the persistent object stream:
- each object is `tag[4] or u32 class-id`, u32 size, u32 version, then the payload, padded to an even length;
- a `SIMG` group's payload is a child count, the children, then their names.

Classes registered with a numeric id store that id where the tag would be: 256 =
`StaticShape`, 268 = `StaticInterior`. All three files parse completely: **380 objects in 16
classes**, every tag and id resolved through `persist_classes.csv`.

**Version check: 16/16 match.** For every class, the binary's `version()` (vtable slot 2)
returns the version stored in the files. Ten are trivial (the inherited default returns 0).
Six are real checks: StaticShape 7, Turret 6, StaticInterior 4, SimTerrain 3, SimSky 2,
SimPlanet 1. The two Starsiege-only classes return their version from a global (0x6DD984 = 7,
0x73D938 = 4). Each class's `read()` (slot 0) is listed: the Starsiege-only loaders include
`Turret::read` 0x446518, `StaticShape::read` 0x458B90, `StaticInterior::read` 0x45A63C,
`ESNavMarker::read` 0x49046C, `ESDropPointGroup::read` 0x48F3A8 and `Herc::read` 0x4A81EC.

Observations:
- Turrets carry an AI file name (`turretFire.ai`): turret AI also uses the Bayesian nets.
- The WAR map places six `HERC` objects (AI vehicles with marker paths). Their payloads look
  scrambled, not like plain fields, so mission-placed vehicle configs appear encoded.
  `Herc::read` (0x4A81EC) is where to confirm and decode that.

## 11. Vehicle configurations decoded (`VEHICLE_CONFIG_FORMAT.md`)

Inputs (chat uploads, not stored here): `Recluse.fvh`, `Platinum_Guard_Executioner.fvh`.
These are not encrypted: they are LZH-compressed. `Herc::read` (0x4A81EC) wraps its input
in an `LZHRStream` (constructor 0x570B08) and calls `Vehicle::read` (0x484B58) through it.
`scripts/lzh_decode.py` is an independent decoder for Darkstar LZH (classic LZHUF
parameters, confirmed in the Tribes headers). It decodes both files and the six HERC objects
in the WAR mission. The decoded records hold:
- the vehicle id (26 = Recluse, 56 = Platinum Executioner 2, as in `defaultVehicles.cs`);
- one component id per mount point, every id in a component range from `dat*.cs`;
- the weapon list, by `newWeapon` id.

`scripts/decode_vehicle_config.py` prints them. The tail of mission vehicles (AI/path
state) is not decoded yet. Any other Darkstar data that goes through `LZHRStream` can now
be read too.

## 12. Recordings (.rec) — superseded: now fully decoded, see `RECORDING_FORMAT.md` (§21)

Inputs (chat uploads, not stored here): `war.rec`, `urban_onslaught.rec`,
`cybrid_vs_human_450mhz_required(0).rec`. Established from the code:
- **Writer**, `PacketStream::handlePacket` (0x690640), record mode: optional u32 time delta
  (only when the byte at 0x73C8D8 is 0), then `0xFF`, u16 length, packet bytes.
- **Reader**, `PacketStream::processRecorder` (0x690DB8), playback mode: reads a type byte.
  `0xFF` means a packet, which goes to `handlePacket`. Any other value *t* selects recorder
  client *t* (table at `[this+0x58]`), whose virtual `+0x6C` reads its own payload. After
  each record it reads a u32 next-time value.

Observed in the files: a 25–247-byte header with the version string `V 000.305`; runs of
hundreds of `0xFF` packet blocks interleaved with single `0xFE` bytes; and `0x01`
client records of varying length. `scripts/parse_recording.py` walks this and parses 4–9% of
each file before reaching a `0x01` record whose format is not known yet. Open questions:
how the u32 time the reader expects appears in the file, what `0xFE` is, and the format of
client 1. Next: find recorder client 1's class through the table at `[+0x58]` and disassemble
its `+0x6C` reader. Packet bodies are BitStreams (ghost updates, net events) and are not decoded.

## 13. Saved games — superseded: now fully decoded, see §23 and `SAVEGAME_FORMAT.md`

The first pass found that a save is one LZH stream holding pilots, a mostly-zero block and four
`HERC` configs. §23 replaces the guesses with the writer's actual layout.

## 14. Training missions and scripts

Inputs (chat uploads, not stored here): `training1-4.mis`, `training_fns.cs`, `training1.cs`.
- The mission parser now covers **574 objects in 7 missions, 18 classes**. New classes are
  `Tank` (TANK, read 0x439234) and `Snowfall` (SNOW, read 0x55105C). **Version check: 18/18 match.**
- The training vehicles decode with the vehicle decoder. The training-3 targets are unarmed
  (every hardpoint 0), which fits a target-practice mission.
- Every command the training scripts call is registered in the exe (mostly by `ESBasePlugin`),
  **except `disableNavMarker`**, which does not exist anywhere in this build. Those calls fail
  at runtime, probably a command removed before release.
- Engine callbacks the scripts define, and where the exe fires them (`script_callbacks.csv`,
  added to the master table as method `script-callback`, conf 60):
  - `onMissionStart` from 0x41F238;
  - `player::onAdd` from 0x41F4F8, reached from `ESCSDelegate::onConnectionRequested`;
  - `onSPClientInit` from 0x46DAE4, with callers including `Vehicle::processEvent`;
  - `vehicle::onAdd` / `vehicle::onDestroyed` from 0x47A220, the vehicle script-callback
    dispatcher called by `vehicleEvent__executeScript`.

## 15. Community AI missions (Artificial_Intelligence_01-03)

Inputs (chat uploads, not stored here): three community deathmatch missions with AI pilots
(`.mis` plus `.cs`).
- Missions: **945 objects in 10 missions, 19 classes, version check 19/19**. New class:
  `SimStarField` (SKSF, v2; `version()` at 0x6B1F78 returns 2).
- **AI pilot data blocks.** The scripts define `Pilot` objects with tuning fields: `skill`,
  `accuracy`, `aggressiveness`, `activateDist`, `deactivateBuff`, `targetFreq`, `trackFreq`,
  `fireFreq`, `LOSFreq`, `id`, `name`. All are present in the exe. The distinctive ones are
  referenced in **0x554998**, the function that also registers the `dynDataWriteObject`…
  commands. So AI pilots are a dynamic-data block type, and 0x554998 is the dynamic-data
  plugin's init (the string anchor already names it `FearDynamicDataPlugin::init`).
- **`order()` keywords** exist with capitals (`Guard`, `Speed`, `Clear`, `ShutDown`, `Cloak`),
  so the order parser compares case-insensitively. `Cloak` is referenced from Vehicle vtable
  slot 74: a hint that this Vehicle-introduced virtual handles orders (not yet a name).
- **More callback sites** (`script_callbacks.csv`, now 7): `player::onRemove` from 0x41FD8C;
  `onMissionEnd` from 0x420344 and 0x540D00; `vehicle::onArrived` through the same vehicle
  dispatcher, 0x47A220. `onMissionLoad` and `setDefaultMissionOptions` are not fired by the engine:
  `onMissionLoad` is absent from the exe, so the shared mission script library must call it.

### 15a. WAR_Martian_Standoff.cs (stock WAR mission script; chat upload, not stored)
- One more Pilot field, **`orderFreq`**, is registered in the same function (0x554998). The full
  Pilot field set is now 12 names.
- `order()` keywords also include `MakeLeader` and `Formation` (both in the exe). The `Formation`
  string is used in **0x42F8B0** (unnamed): a candidate for the AI order or formation parser
  (guess, confidence 40). The formation name `wedge` is not stored as a plain string, so
  formations are probably numbered or parsed some other way.
- **More callbacks**, all present as strings:
  - `vehicle::onScan` fires through the vehicle dispatcher 0x47A220.
  - `structure::onDestroyed`, `trigger::onEnter` and `trigger::onContact` are prefixed with the
    object's name at run time (e.g. `redGen1::structure::onDestroyed`).
  - `missionEndConditionMet` is referenced from 0x4B2A9C (FearPlugin::init), so it is an engine
    command, not a script function.
- Every call the script makes is either a registered command, a `multiplayerStdLib.cs` function
  (`timeDifference`, `Zen::*`, `antiTeamKill`, the sound helpers) or `deleteVariables` (in the exe,
  through a registration path the extractor misses).
- A bug in the script: `trevorsCloneVehicle` uses `$respawnDealNoHq` (misspelt), which is
  empty, so a dead AI hulk is deleted after 10 s rather than after the respawn delay.

## 16. Cybrid campaign missions (CA4–CE4; chat uploads, not stored)

Inputs: 12 campaign `.mis` and 17 mission `.cs` files, covering CA0–CE4.
- **Missions: 2,145 objects in 22 missions, 24 classes, version check 24/24.** The new classes
  are `ShapeGroupRep`, `Flyer` (FLYR, which the vehicle-config decoder already handles), plus three camera-path
  classes: `SimCameraPathGroup` (SCPG), `SimCameraPathRep` (SCPR) and `SimCameraWaypoint` (SCPW),
  all v0. They are used for the end-of-mission spline cameras. The version check is now run by
  `scripts/mission_class_table.py`.
- **The data-block fields are all in the exe:** 15 `MissionBriefInfo` fields (including
  `endCinematicRec`/`Smk` and `successWavFile`), the 5 `MissionBriefObjective` fields, both
  `DropPoint` fields and all 12 `Pilot` fields.
- **AI order keywords.** 15 are used and all are in the exe: guard, attack, speed, makeLeader,
  formation, shutdown, holdPosition, holdFire, flyThrough, clear, height, cloak, useActiveRadar,
  zigZag and retreat. String users: `zigzag` 0x47EAE4, `retreat` 0x47EE80, `Formation` 0x42F8B0,
  and `Cloak`/`UseActiveRadar` Vehicle vfunc 74 (0x483B98). So the order handling is spread
  across 0x47Exxx and Vehicle slot 74 (guesses). Formation names are user-defined
  (`newFormation`), which explains why `wedge` is not in the exe.
- **AI messages to `vehicle::onMessage`:** `ArtilleryHit`, `ArtilleryMissed`, `ArtilleryInRange`
  and `ArtilleryOutOfRange` come from **0x46DAE4**; `ArtilleryOutOfAmmo` from 0x47B6CC;
  `TargetDestroyed` from 0x46DAE4.
- **Correction:** 0x46DAE4 is not only "fire onSPClientInit". It is a 26-case switch on the
  message type at `[edx+0x20]` (2.5 KB). It also sends the artillery messages and holds a
  "cheater kicked, vehicle definition id" check. It is renamed in `script_callbacks.csv` as a
  server event dispatcher (confidence 60).
- **More callback sites** (`script_callbacks.csv`, now 11):
  - `turret::onAttacked`/`onDestroyed` from 0x445670 (Turret StaticShape vfunc 65);
  - `structure::onAttacked`/`onScan` from 0x452E20 (StaticShape vfunc 65);
  - `<path>::camera::waypoint%d` from 0x4955E8;
  - the vehicle dispatcher 0x47A220 also fires `onAttacked`, `onDisabled`, `onMessage`,
    `onNewLeader` and `onSpot`.
- **Script bugs in the stock campaign** (calls to commands that do not exist, which fail at run
  time): `deselectNavMaker` (CC3), `killChanel` (CE3; the real command is `killChannel`) and
  `updatePlpoanetInventory` (CA4). The CA4 typo means that mission's `win()` path skips
  the planet-inventory update.
- Not bugs: `#` begins a line comment (the Tribes `scan.l` has the rule `"#"[^\n\r]*`), so CA2's
  `InventoryWeaponSet(...); #Blaster` is valid. In CA1 and CA2 an `if (obj.status = ...)`
  assignment always succeeds, so the effect (the objective is marked failed) is the same as intended.

## 17. AI orders and the SimEvent dispatch (code analysis)

Details are in `AI_ORDERS.md`. In short:
- `order()` goes through HercPlugin to `parseOrder` (0x4AD848; the name comes from its own error
  strings) or to `parseTurretOrder` (0x4492D4). That builds an `IssueOrderEvent` (type 0x464),
  delivered through `processEvent` to `Vehicle::onIssueOrderEvent` (0x4AF8C4),
  `Flyer::onIssueOrderEvent` (0x4428F0) or `Turret::onIssueOrderEvent` (0x4494E0).
- The keyword table at 0x6ECC9C has 17 orders with bit-flag ids. Two of them work but no
  shipped script uses them: `Rotation` and `Acknowledge`.
- **Event types:** all 70 `SimEvent` subclasses now have type ids (`event_types.csv`), and the
  `processEvent` switches of 6 classes are decoded (`event_dispatch.csv`).
  `code_analysis_names.csv` adds 58 names (confidence 55–80) that `build_master.py` merges as
  method `code-analysis`. The master table now proposes names for 4,270 `sub_` functions.
- **Correction:** 0x46DAE4 is `Vehicle::onSimMessageEvent` (processEvent case 0x401), not a
  server dispatcher.
- **Script bug:** an unknown `Speed` value silently becomes `low`, so CE2's `meduim` slows its
  patrols.

### 16a. Human campaign missions (HA1–HE3; chat uploads, not stored)

Inputs: 9 `.mis` and 11 `.cs` files. **Missions: 2,959 objects in 31 missions, version check still
24/24; no new classes.**
- Every order keyword, `Speed` value, briefing field and callback used is in the exe. Two items
  are new here and both are in the exe:
  - `vehicle::onTargeted`, fired by the vehicle dispatcher 0x47A220;
  - the briefing field `scrambleNextMission`, registered in 0x554998, like the Pilot fields.
- **Script bugs.**
  - HA1 Flashburn: `patrolA::vehicle:onAttacked` has a single colon, and
    `convoy::onNewLeader` lacks `vehicle::`. The engine fires
    `<name>::vehicle::onNewLeader`, so neither handler can run (inferred from the callback
    strings, confidence 70).
  - HA2 Stealing Thunder: `iSafe(` should be `isSafe(`, so disabling the cargo ship never
    adds the recovery order on that path. Also `this != $harabecId` is missing its `%`.
  - HE1 A Spear In The Dark: `dbehco` should be `dbecho`. Debug only.
- **Second batch (scripts only: HA0, HA3–HA6, HB1, HB3, HB4, HC2).** All calls resolve.
  There is one more briefing field, `preDebriefRec` (HB3), and it is in the exe. Misused
  `order()` calls:
  - HA4 `order($imp3, medium, high)` uses an invalid keyword. `parseOrder` prints "unknown
    order", and the patrol's speed is never set.
  - HB3 `order($talon, HoldPosision, false)` misspells the keyword, so it fails the same way
    and the Talons stay on hold-position.
  - HA3 `order(..., Formation)` and HB4 `order("MissionGroup/Convoy", formation)` have no value.
    The order cases need more than two arguments, so these print "Order: too few arguments".
- **Other script slips that don't stop the scripts running:**
  - HB4 sets `$conArrived8` where it means `$conArrived9`, so arriving at that waypoint again
    re-triggers its drop-ins (blocked only by the drop-in guard). It also has a
    `"MissionGrop/Convoy"` typo inside a `pick()`.
  - HC2 compares `"nexusDestoryed"` against the `nexusDestroyed` value it was passed. The
    misspelling never matches, but the branch only sets an unused message.
  - HA0 objective 3 uses HA1's bitmap tag.
- Some Pilot blocks set `skill` or `aggressiveness` to 2.0 (HE3, HD1). How values above 1.0 are
  used is not yet traced.

## 18. The community install and the 1.003 exe (`CROSSBUILD_1003.md`)

Input: the owner's install folder `C:\DynamixStarsiege` ("Starsiege v1.003r + 1.004r", dated 7/1/21), read through the device link. Only small text files and the exes were copied.
- Its `Starsiege.exe` is a **community-patched 1.003r** (build string "Jun 7 1999", sha256 `7dde1c9c…6c185b`). The project's exe is the patched 1.004r ("Aug 13 1999"). Neither is untouched retail.
- `scripts/crossbuild_match.py` pairs **8,789** functions across the two builds: vtable slots 3,883, callee propagation 2,892, ordered gap fill 1,426, unique string sets 588. Output: `crossbuild_1004_1003.csv`.
- **Independent check against memstar.** The Nova mod loader `mem.dll` is built from memstar (MIT, github.com/PlagueDog/memstar @ 8725ed86). Its hand-made per-version address table has 813 pairs with both a 1.003 and a 1.004 value. 238 of those fall inside paired functions: 236 agree, and in the other 2 the memstar 1.003 value lands mid-instruction, so memstar is wrong there.
- **What 1.004 added** (`strings_new_in_1004.csv`, 78 functions):
  - the client/server version handshake (`allowOldClients`, upgrade message);
  - the "cheater kicked" check in `Vehicle::onSimMessageEvent`;
  - `ignorePlayer` chat ignore;
  - custom-map version messages in `SimTerrain::onAdd`;
  - T2 terrain stats and detail variables;
  - ARB multitexture (1.003 has SGIS only);
  - the component Definition RTTI classes;
  - `$hackfix::vehicleTurnEpsilon`.
- memstar names at 79 function starts agree with ours where both exist, and give hints for about 9 more `sub_`s (BitStream readInt 0x56D4A0, cockpit shake 0x46BE30, …). They are recorded in `memstar_function_pairs.csv` and `memstar_multipointers.csv` and are **not** merged into the master table, because they are hook nicknames.

## 19. AI decision networks (`AI_BAYES_NETS.md`)

The 9 `extras/AI/*.ai` files are fully parsed by `scripts/parse_ai_bnet.py` (dump: `ai_networks.txt`). They are small Bayesian networks: `BNET` header plus `BNOD` nodes, each with states, parent ids and a probability table. The engine classes are `BayesNet`, `BayesNode`, `ChanceNode` and `ResourceTypeBayesNet`. There are four nets per vehicle:
- **fire**: an AND of range, lock and weapon ready;
- **maneuver**: picks one of circle, flank, zigzag, straightstop, snipe, straffe or ram, from evidence such as skill, taking fire, aggressiveness and damage;
- **retreat**;
- **target part**.

Turrets use only a fire net.

Loaders were found and added to `code_analysis_names.csv` (11 names, confidence 55–70), so the master table now proposes names for 4,281 `sub_`s:
- `Vehicle::loadAIData` 0x47CDF0, which takes the four file names from the vehicle data block at +0x90/+0xB0/+0xD0/+0xF0;
- `loadFireAI` 0x47E728, `loadTargetPartAI` 0x47E910, `loadManeuverAI` 0x47EAE4, `loadRetreatAI` 0x47EE80;
- `Turret::loadFireAI` 0x448A30;
- `BayesNetInstance::bindState` 0x6C48AC.

This replaces the §15a/§16 guesses that 0x42F8B0 and 0x47EAE4/0x47EE80 parse orders: 0x42F8B0 is `maneuverName`. The inference code that evaluates the tables is not found yet.

## 20. IDA Free and Ghidra on the owner's PC; AI inference decoded

Set up on 2026-11-15/16 on the owner's Windows PC (folder `C:\claude`, reachable from Claude sessions through the device link).
- **IDA Free 9.5** has no IDAPython; it runs IDC only. `apply_starsiege_names.idc` (generated from the Python script) renamed 4,228 functions. The database is `C:\claude\Starsiege_1004.exe.i64`, with compiler Borland C++ and default convention Fastcall.
- **Ghidra 12.2** runs headless (`scripts/run_ghidra_export.bat` + `scripts/SSExport.java`).
  - Import uses the `borlandcpp` compiler spec, whose `__fastcall` passes arguments in EAX, EDX, ECX. That convention is applied to every function.
  - It also applied 4,227 of our names and created 2,553 functions the IDA list lacked.
  - It exported decompiled C for **12,248 of 12,249 functions** to `C:\claude\ghidra_export\ss_XXXXXX.c` (one file per 64 KB, plus `index.tsv`). Look a function up with `scripts/gfn.py <dir> 0xADDR`.
  - The export is IDA/Ghidra output from the owner's own exe and stays on the owner's PC. It is a reconstruction, not original source.
- **First use: the AI networks** (`AI_BAYES_NETS.md`).
  - Evaluation is a single forward pass in topological order: P(state) is the sum over parent-state combinations of the table entry times the product of the parents' P.
  - Each state's value lives in a vehicle field that `bindState` points it at.
  - The vehicle code fills evidence (pilot skill and aggressiveness are fed straight in as probabilities), evaluates, and then:
    - fires a weapon if P(Fire) > 0.5;
    - picks the highest-scoring maneuver;
    - aims at the highest-scoring target part.
  - Corrections:
    - maneuver ids are 1 StraightIn, 2 Snipe, 3 Ram, 4 Strafe, 5 Flank, 6 Circle, 7 Formation;
    - `bindState` redirects a slot to a vehicle field (it does not return one).
  - Pilot values of 2.0 (§16a) push probabilities outside 0–1 (inferred, confidence 60).
- `code_analysis_names.csv` now has 88 names. The master table proposes names for 4,295 `sub_` functions.

## 21. Orders and recordings decoded (Ghidra export)
- **Orders** (`AI_ORDERS.md`, "Inside the handlers"):
  - The order keywords are the same bits as the vehicle's order flag word at +0x750.
  - Long-running orders are objects with `accept` (push onto the stack at +0x754) and `activate` (point the navigator at the target).
  - `Formation` and `Rotation` issued to the leader hand each group member a numbered slot.
  - `orderSquadMate` orders make the AI answer with a radio message (0x47B770).
  - Correction: the Speed level is event +0x30.
- **Recordings** (`RECORDING_FORMAT.md`): all four shipped `.rec` files parse 100%.
  - They use the frame-stepped mode: 0xFE ends a frame, and there are no timestamps.
  - Records are network packets (0xFF) or player-client records: version, camera, vehicle control state (Vehicle vfunc 76, now named `readRecordedControls`), target, weapon groups and chat.
  - Packet bodies: the header and the event section (client 0) are fully decoded, with all 69 event types, including a Huffman string decoder rebuilt from the exe's own tables. This gives a complete chat, kill, player and score timeline (`scripts/ssnet.py`). Object updates (ghosts) and the player client section are next.
- Master table: 4,306 `sub_` functions now have a proposed name; `code_analysis_names.csv` has 120 entries.

## 22. Vehicle virtual slots 55–76 (Ghidra export)
Vehicle adds 22 virtuals (slots 55–76). Fifteen now have behaviour-based names, applied to every Vehicle/Herc/Tank/Flyer implementation: 49 functions in `code_analysis_names.csv`, confidence 45–80.

| slot | name | basis |
|---|---|---|
| 55 | onImpact | Herc plays impact sounds by kind and cancels velocity; the base broadcasts a message to the clients ghosting the vehicle (conf 45) |
| 57 | setPowered | toggles the power bit (+0x5D4 0x40) and plays IDSFX_REACTOR_ON/OFF; this is the vfunc +0xE4 that `applyOrderShutDown` calls (conf 75) |
| 60 | initShapeNodes | finds shape nodes (`cockpit_`, `head0`, Herc eye/`camera`) |
| 62 | getEyeTransform | Herc returns the eye node transform; the AI calls it via +0xF8 |
| 64 | setVehicleType | stores the vehicle id/definition (+0x200/+0x204) and loads the shape |
| 66 | loadSoundAnimEvents | loads the `Herc_sae` resource |
| 67 | initialize | post-add setup: shape nodes, weapons, squad, power, AI data |
| 69 / 70 | updateAimVector / setAimFromVector | aim angles +0x444/+0x44C, clamped to +0x450/+0x458 (Tank: turret angle) |
| 71 | getMountPosition | weapon mount or muzzle position by index |
| 72 | getEyePosition | translation of slot 62 |
| 73 / 74 | writePacketControlled / readPacketControlled | the controlled-vehicle network state (see `RECORDING_FORMAT.md`) |
| 75 / 76 | writeRecordedControls / readRecordedControls | recording sub 4 kind 1 |

Still unnamed:
- slot 56: Herc returns +0xD1C, the others return 0;
- slot 58: transform/velocity helper; Herc's onImpact calls it with the negated velocity;
- slot 59: Herc initialises per-part arrays;
- slot 61: returns 6 for Herc, −1 for Vehicle and 0 for Tank/Flyer;
- slot 63: returns a pointer to class-specific data (+0xD04 Herc, +0xCC8 Tank);
- slot 65: tests +0x210 == 0;
- slot 68: empty in Herc/Tank.

## 23. Saved games decoded (Ghidra export)
Details are in `SAVEGAME_FORMAT.md`; the parser is `scripts/parse_save.py`.
- **Code path.** The save dialog (`SaveLoadDelegate`, 0x546E2C → 0x546BD4) calls `SaveGame::saveToFile` (0x55B348). That function wraps a FileWStream in an LZHWStream and calls `SaveGame::write` (0x55B838). Loading mirrors it: 0x55B4B4 → `SaveGame::read` (0x55BC00).
- **Layout.** The file holds, in order:
  - a version (0x16; the loader rejects any other value);
  - the player pilot, the roster and the other pilots;
  - the campaign record, with 10 `SaveGame::Inventory` records;
  - the player's inventory;
  - the logo and squad name;
  - four squad vehicle blobs in the vehicle-config format;
  - three squad slots (roster indices);
  - the list of mission names.
- **Inventory** (RTTI size 0x1530):
  - vehicle stock `u32[256]` by vehicle id;
  - component stock `u32[1024]` by item id (the vehicle lab adjusts it when a part is swapped, 0x4ECD18);
  - an unidentified `u8[256]`;
  - a pilot-available `u8[32]`.

  The first pass's "59 KB zero block" is the ten campaign inventories, most of them empty.
- **Check:** `human15` and the owner's `savedGames\c` both parse to the last byte.
- 18 names added to `code_analysis_names.csv` (now 186 entries). The master table proposes names for 4,324 `sub_` functions.

## 24. Multiplayer loadouts (`PlayerSelectVehicleEvent`)
Details are in `VEHICLE_CONFIG_FORMAT.md`, section "Multiplayer vehicle selection".
- **Wire format.** Event 0x457 carries a u32 player id (2048 + n), then a flag, an 8-bit length, and a persisted vehicle object. That object is in the same format as `.veh` files, including the skin path. Loadouts must therefore compress to 255 bytes or fewer.
- **Check.** All 64 distinct blobs in the four shipped recordings decode with the vehicle-config decoder: 54 `HERC`, 10 `TANK`, and 26 with custom skins.
- **Flow.**
  - The wait room sends the event (0x422AE8).
  - `PlayerManager::setPlayerVehicle` (0x422FB0) stores it. When `$server::FactoryVehOnly` is set, it first rebuilds the loadout as a stock vehicle of the same id.
  - It then rebroadcasts to every player; a player who joins later gets everyone's loadout through the `player::onAdd` path.
  - Nothing in this path checks components or weapons.
- 8 names added; `code_analysis_names.csv` now has 194 entries. The master table proposes names for 4,330 `sub_` functions.

## 25. AI evidence formulas and the retreat decision (`AI_BAYES_NETS.md`)
- **Think loop** `Vehicle::aiThink` (0x47D2BC): per-tick bit schedules run target selection, target part, firing and maneuver choice.
- **Retreat:**
  - who: only vehicles that are not artillery;
  - inputs: the retreat net reads aggressiveness, own armament and fitness;
  - decision: when P(retreat) > 0.6 the vehicle pushes an `OrderRetreat` and radios message 0x1C (0x47F68C).
- **Maneuver evidence**, decoded exactly from the disassembly:
  - taking fire = 1 − 0.1·t over 10 s;
  - skill and aggressiveness are fed in directly;
  - target-damage ramps have breakpoints at 0.33, 0.5 and 0.67;
  - attacker count is one-hot;
  - frontal/behind comes from a facing cosine;
  - detection = ½ frontal + ½ "target is targeting me".
- **Overrides:** no ammo or charge forces Ram; non-vehicle targets can't be rammed; out-of-range targets can't be sniped.
- **Artillery** is the definition flag set by `vehicleArtillery`. It forces Snipe, disables zigzag and retreat, and fires through 0x47B6CC.
- **Fire evidence:** Range = min(1, maxRange/distance + 0.5); a lock/reload test; a composite readiness score.
- **Bugs found** (inferred, not tested in game):
  - the target-armed evidence uses integer `1/n`, so any target with 2+ weapons counts as unarmed;
  - own armament is summed, not averaged;
  - the 0.33–0.5 damage branch produces values above 1 and reuses a stale value;
  - fitness lags one evaluation.
- Correction: 0x47CDC0 is a timer read (taking-fire time), not a damage formula.
- 11 names added; `code_analysis_names.csv` now has 205 entries. The master table proposes names for 4,340 `sub_` functions.

## 26. Vehicle definition fields in use (`DEFINITION_USAGE.md`)
- **Scan.** `scripts/defn_reads.py` scans the Ghidra export for reads through the vehicle's definition pointer (+0x204) and labels them from `definition_fields.csv`. It finds 111 functions and 216 reads (`definition_reads.csv`).
- **New fields:**
  - the AI net names (+0x90/+0xB0/+0xD0/+0xF0) are set by `hercAI`/`tankAI`/`FlyerAI`, in the order fire, target part, maneuver, retreat;
  - +0x110 is the artillery flag;
  - +0x118/+0x124 hold the hardpoint table;
  - +0x180 is a lookup table built at run time.
- **Flyers have no AI nets:** every stock flyer calls `flyerAI("")`, so `flyermaneuver.ai` is never loaded.
- **Movement code named (24 functions, confidence 40–60):**
  - Herc: `updateMovement`, `updateTurnRate`, `updateVelocity`, the gait state machine (`initGaitSpeeds` measures stride per gait; `chooseGaitState` returns stand, walk, run or fast run; a 10-state table at 0x6EB3A4), `updateFootsteps`, the collision sphere and setup from the definition;
  - Tank: turn rate, velocity, tread animation, turret turn rate;
  - Flyer: flight physics, navigation, lean/bank and vertical clamp;
  - shared: `Vehicle::initHardpoints` and the AI navigator.
- The Flyer base-field labels at +0x58…+0x68 look shifted by one column (confidence 50).
- **Second pass:**
  - hardpoint and mount-point tables decoded (`newHardPoint` 0x5C-byte entries at definition +0x128, `newMountPoint` 16-byte entries at +0x118);
  - exact Herc turn and speed formulas from the disassembly:
    - turn limit interpolates from `maxRVSlow` to `maxRVFast` with speed, capped at 100°/s;
    - **top speed comes from the engine component**;
    - leg damage both slows the Herc and biases its steering;
    - a heavy hit of damage kind 0x2B stuns movement, which then recovers at 0.08/s.
- `code_analysis_names.csv` now has 231 entries. The master table proposes names for 4,366 `sub_` functions.

## 27. Components and the engine (`COMPONENTS.md`)
- **Component type table.** It has 23 named type bits at 0x6DA77C (engine 0x4, reactor 0x10, shield 0x8, … fieldStabilizer 0x20000, ammoPack 0x1000000). `newMountPoint` masks and the vehicle's installed-type mask (+0x714) both use these bits.
- **Mounting** (`Vehicle::mountComponent` 0x479EA0):
  - checks size and type against the mount point;
  - registers a damageable part;
  - fills that type's state block in the vehicle (`initComponentState` 0x479ABC; all 23 types mapped to offsets);
  - recalculates mass.
- **Engine** (`EngineState::recalc` 0x411B1C), with m = 1/(100 × mass):
  - top speed = min(maxForPosVel, maxForPosVel × Vel_Rating × m);
  - acceleration = min(maxPosAcc, maxPosAcc × Accel_Rating × m);
  - turn factor = Accel_Rating × m. This turned out to be the unexplained turn multiplier.

  A destroyed engine halves top speed rather than stopping the vehicle.
- **Weapon effects.** The stun comes from the **Disrupter**: projectile 43 = 0x2B, the owner's suggestion, confirmed in `datweapon.cs`/`datprojectile.cs`. A working **field stabilizer** softens it. The same damage handler gives the Cybrid **Radiation Gun** (projectile 42) extra damage to the crew (part 0x43; confirmed by the owner), which a working **life support** blocks. See `DEFINITION_USAGE.md`, "Weapon-specific damage effects".
- **Boosters.** Turbine and rocket boosters share a state block and force full throttle while engaged.
- **Other internal components** (owner's descriptions, confirmed in code; each effect scales with the component's health):
  - **electroHull**: ramming damage × up to 2.5, and collision damage taken × down to 0.5;
  - **ammoPack**: every weapon's ammo capacity × 2 (0x479DA0);
  - **LTADS**: the Spot action designates the current target for artillery, out to 1500 m × the LTADS health.
- **Tanks.** The Tank turn code matches the Herc formula.
- 13 names added; `code_analysis_names.csv` now has 244 entries. The master table proposes names for 4,378 `sub_` functions.

## 28. Community scripting documents checked (`COMMUNITY_DOCS_CHECK.md`)
The owner supplied the M.I.B. squad's scripting tutorial and console function collection (chat uploads, not stored).
- **All 215 calls resolve.** Each is an engine command, a function the documents define, a shipped script-library function, or comes from `TrigonometryStdLib.cs`. All 14 callbacks the documents use exist in the exe.
- **Hidden console unlock confirmed.** The "click below the version number" trick is a `SimGui::GuiHiddenButton` (tag `Eghb`). Its only instance is in `shell/mainmenu.gui`, and its `onAction` (0x504B38) runs `Console::enable(true)` through 0x45BA6C.
- **Trigger callbacks.** `SimTrigger::buildCallbackNames` (0x69467C) builds onEnter/onContact/onLeave, which the documents use, plus onAdd/onEnabled/onDisabled, which they don't mention (`script_callbacks.csv` now has 12 rows).
- The documents' player ids (2049…) match the network finding of 2048 + n.
- **Rock's server admin scripts** (Turkey Shoot configuration, the wrapped stock callbacks, the admin stubs) also resolve, apart from the hooks in the missing `RocksTurkeys.cs`. Two engine mechanisms they rely on are now located:
  - mission rotation (`PlayerManager::cycleToNextMission` 0x4205BC walks `$MissionCycling::Stage%d`; an empty stage loops back to Stage0);
  - scoreboard columns, which call whatever function `$ScoreBoard::PlayerColumnFunction%d` names.
- `code_analysis_names.csv` now has 247 entries. The master table proposes names for **4,380** `sub_` functions.

## 29. Retail and pre-release builds (`RELEASE_BUILDS.md`)
The owner's archive (`C:\claude\other_starsiege_files`) holds:
- the retail CDs;
- the January 1999 beta disks;
- six Players Council test builds (Aug–Dec 1998);
- the earlier "ATR" builds;
- the demo;
- the official patch programs.

Read so far:
- **Retail 1.000** (`Feb 20 1999`, sha256 `42569d34…`): the first untouched Dynamix exe in the project. It was taken from the CD's InstallShield 5 cabinet with the new `iscab.py`; the raw CD image was read with `iso_bin.py`. Cross-build match to 1.004: 7,117 functions (`crossbuild_1004_1000.csv`).
- **Players Council Aug 26 1998** (build string `Aug 3 1998`, protocol `V 000.147r`): a complete uncompressed pre-release game plus Dynamix design documents.
- **Recording protocol.** The shipped recordings use `V 000.305r`, between those two builds (see §30 for the outcome).
- pefile and capstone are now usable (offline wheels; capstone needed a musl→glibc relink, see `RELEASE_BUILDS.md`).

## 30. Every test build read; the demo recording; the ghost section (`RELEASE_BUILDS.md`, `RECORDING_FORMAT.md`)
With 7-Zip on the PC, every disc image was converted and listed there. Only the needed files came across.
- **Build ladder.** Each test build has its own exe and network protocol string:

  | date | protocol |
  |---|---|
  | Jul/Aug 1998 | 0.147 |
  | Sep 18 1998 | 0.183 |
  | Oct 7 1998 | 0.198 |
  | Oct 26 1998 | 0.215 |
  | Nov 12 1998 | 0.230 |
  | Dec 10 1998 | 0.249 |
  | Jan 8 1999 (beta) | 0.263 |
  | Feb 20 1999 (retail) | 1.000 |
  | Mar 26 1999 (demo) | 1.000 |

  All nine exes are kept in the workspace (hashes in `RELEASE_BUILDS.md`). No 0.305 build exists in the archive.
- **The demo ships a 1.000 recording** (`war_1.rec`, a WAR match). Its whole event timeline decodes: joins, vehicle selections with loadout blobs, kills, chat, score tables and "Yellow team wins!".
- **Correction.** The "extra counter" that I had blamed on the shipped recordings' older protocol also appears in the 1.000 recording. It was my own misreading. In recordings the player-client section is present but empty (`PlayerPacketStreamClient` reads only when its +0x58 flag is set). The ghost section follows at once: flag + int(3) id size, index width 7, ghost indices rotating one per packet. The four 0.305 files show the same layout, so they are not blocked by a protocol change at this level.
- **Network class ids.** Ghost records name classes with a 10-bit id, the registration's second id (+0x94). Recovered: Herc 257, Tank 267, Flyer 274, Turret 265, StaticShape 256, ESNavMarker 262, SimTerrain 2, SimSky 5, and others (`ssnet.NET_CLASS_IDS`).
- The remaining packet work is the per-class `unpackUpdate` readers, tested against `war_1.rec` with the retail exe.
- `iscab.py` now also reads the single-file cabinets on the late-1998 discs. New PC-side helpers: `convert_isos.bat`, `bin2iso.ps1` and `pick_files.bat` (`RELEASE_BUILDS.md`).
- The Vault's `1.005test.exe` is a small stub with a compressed payload in a format I did not identify; it was set aside.

## 31. What the test builds reveal (`PRERELEASE_FINDINGS.md`)
The eight test builds were compared string by string and class by class against retail and 1.004.
- **No debug builds.** None has source paths or assert text, so the developers' file and function names were never shipped. The only exception is one `code\console.cpp` path in Dec 1998.
- **Developer names recovered:**
  - the component definition fields (`techLevel, combatValue, mass, maxDamage, size`); these confirm our labels and name +0x14 `maxDamage`;
  - the explosion parameters (`mass, outwardImpulse, typeMask, spawn-timeout, dist, radius`);
  - the component display names;
  - argument lists for several script commands (`SetHercOwner`, `dropPod`, `forceScope`, `setVehicleRadarVisible`, …).
- **Features cut before release:**
  - modem and serial-cable multiplayer (TAPI and null-modem transports, until Dec 1998), plus IPX;
  - a campaign reputation and tech-level unlock system with a casualty and new-technology debrief (Sep 1998);
  - targeting and missile-lock alerts;
  - server switches to allow or ban Hercs, Tanks, Flyers and alien tech;
  - a particle system;
  - per-effect graphics detail settings and a widescreen option;
  - AI tuning debug output;
  - a time limit on the test builds.
- **Timeline** (`class_first_build.csv`):
  - 913 classes, 171 of them Starsiege-only, existed by Aug 1998.
  - The campaign shell, squad screens and AI order classes arrived in Sep 1998.
  - IRC and admin tools followed in Oct, drop pods in late Oct.
  - Footprints and the `SSTimerSet` schedules arrived in Jan 1999.
  - `DustManager`, `Damage::Component` and the tutorial first appear in retail.
  - 19 Starsiege-only classes (mainly the component `…Definition` classes) were added after retail.
- 655 removed strings are listed in `prerelease_only_strings.csv`.

## 32. Dynamix's Aug 1998 documents checked (`DESIGN_DOCS_CHECK.md`)
The manuals shipped with the Aug 1998 test build (Herc systems, vehicles and weapons, menus, release notes, game-mode rules) were checked against the code and against that build's own data. `extract_vol.py` now decodes its LZH-compressed `scripts.vol`.
- **Agrees with the code:**
  - Hercs turn faster at low speed (all 33 rotation lines have maxRVSlow > maxRVFast);
  - the engine sets top speed up to the chassis limit;
  - mission cycling;
  - the connection types (which included the modem and serial options later cut).
- **Balance change found:** Sparrow missiles locked in 2 s and reloaded in 1 s in Aug 1998, as the manual says. Retail has 3 s and 2 s.
- **Loadout limits:** `$server::TechLevelLimit`, `CombatValueLimit`, `MassLimit` and the team limits exist from Aug 1998 to 1.004. The only enforcement found is in the vehicle-customisation screen (0x4F3390 removes over-level items), so they appear to be client-side.
- **Also from the Aug 1998 scripts:**
  - single player was a hidden local server running `E3M_Earth_SP`;
  - a studio file `starsiege.ilc` switched on the developer console;
  - King of the Hill and Swarm modes were dropped before retail.
- **Behaviours to trace next:** the manuals spell these out, so they give targets for the open code work:
  - the shared energy pool and system shutdown;
  - charge-scaled energy weapons;
  - active and passive sensors with cloak;
  - shield balance and tracking;
  - the requirement to power down on repair pads.

## Files in this project

| file | what |
|---|---|
| `function_names_master.csv` | one row per function with any name evidence: best name, method, confidence, flags |
| `verified_matches.csv` | per-named-function evidence breakdown (calls/strings/consts/vtable/size) |
| `rtti_classes.csv` | RTTI types: tpid, name, size, bases, vtables |
| `ctor_dtor_candidates.csv` | functions that store a class vtable |
| `starsiege_only_classes.csv` | classes absent from the Tribes tree, with own-function ranges and strings |
| `console_commands.csv` | script command registrations (function, id, name) |
| `command_handlers.csv` | command → plugin callback switch-case address (610 mapped) |
| `definition_layouts.md` / `definition_fields.csv` | recovered field offsets of Herc/Tank/Flyer/weapon/mountable definitions |
| `tag_refs.csv` | instructions that use a SimTag id, with the tag name |
| `definition_ctors.csv` | the 14 component-definition constructors called by DatPlugin |
| `PATCH_SCRIPT_CHANGES.md` | what the loose (patched) scripts change against `scripts.vol` |
| `missing_functions.csv` | 37 functions the IDA list lacks (vtable targets and gap call targets) |
| `mission_classes.csv` | classes found in .mis files: tag/id, versions, version()/read() addresses, check result |
| `VEHICLE_CONFIG_FORMAT.md` | .fvh/.veh, mission-vehicle and network-loadout format: LZH container plus decoded loadout fields |
| `SAVEGAME_FORMAT.md`, `scripts/parse_save.py` | campaign save format, fully decoded, and its parser |
| `script_callbacks.csv` | functions that fire engine-to-script callbacks (onMissionStart, vehicle::onAdd, …) |
| `persist_classes.csv` | persistent class registrations: tag or id, read() function, files that use it |
| `ted_commands.csv` | TedPlugin commands with handler addresses |
| `STARSIEGE_ONLY_NOTES.md` | first reverse-engineering notes on the vehicle/game code |
| `CROSSBUILD_1003.md`, `crossbuild_1004_1003.csv` | 1.004 ↔ 1.003 function pairs, method and checks |
| `strings_new_in_1004.csv` | 1.004 functions referencing strings absent from 1.003 |
| `memstar_multipointers.csv`, `memstar_function_pairs.csv` | memstar's per-version addresses (MIT) and their containing functions |
| `RECORDING_FORMAT.md`, `scripts/parse_recording2.py`, `scripts/ssnet.py` | .rec format, complete walker, packet decoder (events, ghost header, network class ids) |
| `RELEASE_BUILDS.md`, `crossbuild_1004_1000.csv`, `scripts/iso_bin.py`, `scripts/iscab.py` | retail/beta/pre-release build inventory, CD image and InstallShield readers, 1.004↔1.000 function pairs |
| `COMMUNITY_DOCS_CHECK.md` | the M.I.B. community scripting documents checked against the exe |
| `COMPONENTS.md` | component type bits, mounting, per-type state blocks, engine speed/turn maths |
| `DEFINITION_USAGE.md`, `definition_reads.csv`, `scripts/defn_reads.py` | which functions read which vehicle-definition fields at run time |
| `AI_BAYES_NETS.md`, `ai_networks.txt` | .ai Bayesian network format, dumps and engine loaders |
| `PRERELEASE_FINDINGS.md`, `prerelease_only_strings.csv`, `class_first_build.csv` | developer names, cut features and the class timeline from the 1998 test builds |
| `DESIGN_DOCS_CHECK.md` | Dynamix's Aug 1998 manuals checked against code and data |
| `scripts/make_ida_idc.py` | generates the IDC script that applies names, comments and types in IDA Free |
| `scripts/convert_isos.bat`, `bin2iso.ps1`, `pick_files.bat` | PC-side 7-Zip helpers for the disc archive |
| `scripts/*.py` | the pipeline (stdlib only; run with `python3 -I`) |

Pipeline order: `parse_function_list` → (objdump on a copy with non-function bytes blanked) →
`analyze_binary` (with the list) → `index_source_strings` + `parse_src_classes` (Tribes tree) →
`match_strings` → `extract_rtti` → `verify_matches` → `propose_sub_names` →
`name_virtual_overrides` → `extract_console_commands` → `starsiege_only_classes` → `build_master`
→ `read_i64` (on the `.i64`) → `decode_command_handlers` → `extract_vol` (on `scripts.vol`) →
`tag_refs` → `recover_definition_layouts` → `persist_tags` (on the other volumes) →
`extract_ted_commands` → `build_master` (again) → `make_ida_apply_script`.

## Caveats
- A matching name, even with evidence, does not prove the logic is unchanged. Treat `changed_flags` as leads.
- Inline functions and templates have no out-of-line body in the binary. Header-defined
  methods are therefore not counted as "missing".
- Duplicate class names across Tribes files (e.g. D3D vs OpenGL surface code) can pick the wrong file.
- `vtable-slot` names say which class and slot a function occupies, not what it does.

## Next steps
Current priorities (details and starting points in `HANDOFF.md` §6):
1. Per-class ghost `unpackUpdate` readers, tested on the demo's `war_1.rec` with the retail exe (§30).
2. ~~Read Dynamix's Aug 1998 design documents~~ (done, §32). Energy pool and Shield Modulator now decoded (`COMPONENTS.md`). Still from it: consumer registration of shields/cloak/HUD, charge-scaled damage, sensors/cloak, pad power-down; and a diff of the Aug 1998 balance data against retail.
3. Produce an official 1.004 with `s1000to1004_usa.exe` on a scratch retail install and diff it with the community-patched 1.004 (needs the owner's go-ahead).
4. Order handlers and AI self-orders (`AI_ORDERS.md`); check whether `SSTimerSet` drives the AI schedules (§31).
5. Tank and Flyer movement, reactor/battery power, booster factor, gait states (`COMPONENTS.md`).
6. Cross-build function matching along the test-build ladder, to date individual functions (§31).
7. Remaining Vehicle virtual slots (56, 58, 59, 61, 63, 65, 68); `SimGame::init`'s commands; hand review of the 108 flagged and 107 low-confidence matches; the `ES…` GUI `read()` functions and `.dat` tables.

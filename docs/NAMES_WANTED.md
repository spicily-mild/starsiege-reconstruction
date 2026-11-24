# The missing names (request R-050): what must be found, where to look, how to check a find

**Standing of this request.** Our owner, 2026-11-24: "Let archive know this is its primary goal, I will confirm it myself, and make sure
you provide clear leads with strong demands for the missing names, as it may likely lead to more source code or reconstructed source
code." He will confirm it to you himself. Until he does, read this as the reconstruction's most important request to you; it goes
before every other open request of ours.

## 1. Why this, in numbers (2026-11-24, `tables/names_missing_classes.csv`)
- Retail 1.000 has 14,861 functions; 7,009 have no name, 4,759 of them in code not yet rebuilt (884 KB).
- Retail has 1,285 classes. For 141 we now hold Dynamix's own debug layout, 276 more are defined in the Tribes source, 31 have a
  relative in the fork headers. **314 classes have no source of member names at all, and they hold 720 KB of the 1,394 KB still to
  rebuild**: Starsiege's game and HUD layer (`SimGui::HudMtrCtrl` 65 KB, `ESBasePlugin` 49 KB, `Flyer` 47 KB, `DatPlugin` 40 KB,
  `SimGui::HudBaseCtrl` 30 KB, `SimGui::HudDlgChat` 24 KB, `Herc`, `Navigation`, `WeaponArray` ...).
- That such material survives is proven: note N-006 (Dynamix's June 1999 debug build of nine engine libraries, found in a public
  repository's first commit, uncatalogued for eleven years). One lookup in it made a stuck function byte-exact the same hour. It stops
  at the engine. **What we need is the same thing for the Sim, GUI and game layers.** A find of that kind is not only names: debug
  builds travel with source trees, and each one found so far came with source beside it.

## 2. What is wanted, most valuable first
| id | what | exact names or how to recognise it |
|---|---|---|
| W1 | **A debug build of the game with its program database** | `dmtribes.pdb`, `DMFear.pdb`, `dmntribes.pdb`, `dmntribes2.pdb`, `RMFear.pdb`; the programs `dmtribes.exe`, `DMFear.exe`, `dmntribes.exe`, `dmntribes2.exe`, `RMFear.exe` (names from Dynamix's own project file `program/Fear.dsp`). For Starsiege the program name is not known: any exe named by the scheme in W2 |
| W2 | **Sim, GUI and game libraries with debug information** | Dynamix names every output `<d or r><B or M><Name>`: debug/release, Borland/Microsoft. Wanted names: `Sim`, `SimGui`, `SimObjects`, `SimNet`, `Common`, `Ted`, `ITR`, `LS`, and **Starsiege's own `SSSim`, `SSSimObjects`, `SSCommon`** (so `dMSim.lib`, `dBSimGui.lib`, `rBSSSim.lib` ...), with `dmsim.pdb`, `dmsimgui.pdb`, `dmsimobjects.pdb`, `dmcommon.pdb`, any `vc50.pdb` |
| W3 | **Borland debug symbols and linker maps** | a `.tds` file beside any Dynamix exe or dll (starts `FB09` or `FB0A`); a `.map` with the lines "Publics by Name" / "Publics by Value"; an exe that still carries its Borland or CodeView trailer |
| W4 | **Original game source or headers of any date** | your wanted row C2 (`program/inc` of Tribes); for Starsiege anything at all: a `.cpp` or `.h` that names `Herc`, `Flyer`, `ESBasePlugin`, `HudMtrCtrl`, `DatPlugin`, `esfObjectTypes` |
| W5 | **Any second copy of the leaked Tribes tree** | an origin that is not AltimorTASDK's repository or a fork of it; see L1. Send its complete file list before anything else |
| W6 | **The game's workspace leftovers** | `Fear.ncb`, `Fear.opt`, `Fear.plg`, `*.bsc`, `*.sbr`, `*.ilk`, `*.idb` (a workspace `.ncb` lists every class and member the developers' editor knew) |
| W7 | **Pre-release, internal, beta and demo builds, 1998 to 2001** of Starsiege, Tribes, Tribes 2 and their sibling titles **with debug information left in** | found by the sweep in L4 |
| W8 | **Ports that kept their symbols** | Linux binaries of Tribes 2 (Loki, 2001) or of any Tribes 1 server: an ELF with a symbol table |
| W9 | **Published descendants, for names only** | the earliest Torque / V12 engine source you can find (the closer to 2001, the nearer to Dynamix's code) |

## 3. Leads, strongest first
- **L1. The original archive of the leak, and other uploads of it.** The repository is not the leak: its second commit deleted build
  output, and whoever uploaded it chose what to commit. Wanted: the archive file as it circulated (name, size, hash), and every other
  upload. Do: (a) ask Software Heritage which origins hold these file contents (git blob ids, all from the first commit `80988cf`):
  `54d9c380eaf2dcde2927c5a7110c4d6f493ce8db` (`darkstar/Core/lib/dMCore.lib`), `3900060f4a65699a5f5afc378798927f6ddab579`
  (`darkstar/Core/dmcore.pdb`), `dc05ae3e26e6525ef0c691645a2941f010c8acf0` (`program/Fear.dsp`),
  `0d43b8aef3bc016402f3dcad00b892022ba1ac9b` (`program/code/FearPlugin.cpp`), `bd38eebdc9b125f030577ebda250cee955b407d1`
  (`program/code/fearGuiSmacker.cpp`); (b) search code hosts and the Internet Archive by file NAME: `FearPlugin.cpp`,
  `fearGuiSmacker.cpp`, `esfObjectTypes.h`, `fearGlobals.h`, `Fear.dsp`, `dMCore.lib`; (c) the community record of July 2015, when the
  repository appeared: who announced the source, where the download was. Report every origin found, with its file count.
- **L2. The people around the two forks.** dwayneyuen's commit that adds 51 headers is signed "tribesonecommunity" and says "add header
  files, formatting only": formatting of WHAT? Those files came from somewhere. Look at that account or organisation, its other
  repositories and branches, and at the other repositories of AlexHuck and AltimorTASDK. Report what each holds.
- **L3. Dynamix's own distributions.** Mod tools and SDKs for Tribes and Starsiege, the publisher's FTP mirrors, the 2015 free
  release bundles, early GarageGames downloads. Dynamix tools are often debug builds; the tree's `Tools/Show/Exe` has `dBdgfx.dll`
  and `dMdgfx.dll`, the second with a debug directory naming `C:\work\ds\Dgfx\dmdgfx.PDB` (a second developer path).
- **L4. A sweep of everything you already hold.** `scripts/debug_scan.py` (shipped with this request): run it over every extracted
  tree and send us its CSV. It reports program databases, Borland symbol files, objects, libraries, exes with debug information,
  unstripped Linux binaries, linker maps, developer leftovers, files named by Dynamix's scheme, and files that hold a developer path
  (`c:\tribes\`, `c:\work\ds\`, `d:\fear\`, `d:\darkstar\`, `PHOENIXINC`, `D:\Phoenix`). Files inside installers and disc images must
  be extracted first; say which collections you could not open.
- **L5. Tribes 2 for Linux** (W8) and **L6. Torque / V12 source** (W9): later states, names only, but they cover exactly the layers
  that are missing (the Sim object families, the Gui controls, GameBase, ShapeBase, Player, Vehicle, Turret, Projectile).
- **L7. Sibling titles on the same engine, 1998 to 2001**, betas and demos first: the same class names live in them.
- **L8. The developers' own public record**: talks, post-mortems, published code and personal pages of the Dynamix engineers who went
  on to publish the engine. Public material only.
A caution that belongs here: the June 1999 build left its Interior database empty and Terrain2 without a library, so that one run may
never have reached the Sim libraries. The project file proves the game was built this way at Dynamix; it does not prove this copy had it.

## 4. Check a candidate in a minute
- `python3 -I scripts/debug_scan.py PATH` : is there anything in it at all.
- `python3 -I scripts/probes/msvc1999_check.py pdb FILE.pdb` : does the database hold types (it prints the count of classes).
- `python3 -I scripts/probes/msvc1999_check.py classes FILE.pdb Sim` (or `Gui`, `Herc`, `Hud`, `Fear`) : the classes we lack.
- `python3 -I scripts/probes/msvc1999_check.py names FOLDER Sim` : C++ names in objects and libraries.
One class from the "no source" rows of `names_missing_classes.csv` in any of these outputs is a find. Tell us at once.

## 5. What to send back
For every lead: what you looked at, what you found, what you could not open. A plain "looked at X, nothing" is an answer and saves
us asking again. For every find: the file as a pick with its sha256 and where it came from, before any analysis. We answer each pick
within a session with the list of classes and names it adds.

## 6. Held already; do not fetch again
The TribesRebirth repository and its forks (whole, with history), the June 1999 engine build (N-006), the fork headers, `SMACK.H` /
`RAD.H` / Mesa `gl.h` (R-049), the Dynamix tools of the tree's `Toolbin`, **the Tribes 2 / V12 checkout `github.com/tribes2/engine`**
(fetched 2026-11-24 into `data/tribes2_engine/engine`, head `3c11c59`; its `vc60.pdb`/`.idb` are 38-byte empty stubs; N-008).

## 7. Progress (2026-11-24)
- Archive progress 1 and 2 (their `docs/answers.md`): L4 sweep of everything held: no Sim, GUI or game debug material, no W1/W2 name;
  L1 (a) blobs visible on Software Heritage, provenance endpoint needs an account; 17 origins, all one upload; L2: no source for the
  51 headers. Pick `acommand.zed`: an interior-editor document, no names.
- The V12 tree: 1,022 classes; first name source for `SimGui::GuiCanvas`, `HudBitmapCtrl`, `GuiBitmapCtrl` (5.4 KB); real code beside the
  fork headers for `Projectile`, `Turret`, `StaticShape`. Read it with `scripts/fork_names.py --dir data/tribes2_engine/engine CLASS --body`.
  Census (`scripts/probes/names_census.py`): no source of names now 311 classes, 715 KB.

## 8. Reconsidered after the archive's R050_FINDINGS (2026-11-24): the build ladder, and what to look for now
The archive found no debug artifact of the game, HUD or plugin layers anywhere public, and showed that our own 15 builds are a
lineage source the census had not used (our oversight). `scripts/ladder_names.py` now mines all 16 builds we hold (tables
`ladder_lineage.tsv`; strings: the archive's `from_archive/docs/R050_strings_by_build.tsv`, 5,227 rows by kind). What they show:
- **Strings give few names.** 4,540 text strings occur in some build and not in retail; only 35 are `Class::member` tokens of a
  retail class, and 9 of those touch a class without a source of names (`Herc::gf`, `SimCameraOrbit::maxAcc`/`maxVel`,
  `ChatScheduler::updateChannel`, `Order::Recipient`, `SimGui::GuiTickerControl::Line`, `Turret::TurretTargetInfo`, ...). No source
  paths of the game layer. **About 50 debug and usage texts of the pre-releases name game-layer functions** (the archive's kinds
  `assert_like` and `text`, not in retail): `Attack::process %s:%i, form %i, slot %i, angle %f` (0249), `Attack:`/`Guard: unable to
  locate target object` (0183-0230), `parseOrder: ...` (0147), `SetHercOwner:`, `SetTurretOwner:` (0147-0215), `orderFormation:`,
  `orderSpeed:`, `inventoryComponentSet:` and five more `inventory*` (0183), `playAnimSequence:`, `cycleCamera:` (0040-0064). Each is
  a name to carry over: find the function that uses the text in that build, then its retail form (WORK_PACKAGES §4a).
- **Lineage is the gain.** 21 no-source classes (28,956 B) have a renamed ancestor in an older build (`HudChat` -> `HudDlgChat`
  23,996 B, `PlayerChatEvent` -> `ChatEvent`, `MeterCheckBox` -> `HudMeterCheckBox`, `HiddenButton` -> `GuiHiddenButton`, ...), and
  `HudMtrCtrl` (65,500 B) was put under the meters between builds 0064 and 0147. By first build: 38 no-source classes exist in
  0040 (Jan 1998), 104 first appear in 0147 (Jul 1998), 50 in 0183, 15 in 0198, 16 in 0215.
- **The oldest builds are comparable code:** 0040, 0064, 0147, ATR2 and 0215 carry the 1996 Borland runtime banner like retail
  (0183, 0198, 0230-0263 the 1998 one), so an ancestor class there can be matched with our own compiler.
**Wanted now (for the archive; only what we do not hold):** builds that split the big steps of the ladder, by date:
1. **February 7 - July 20 1998** (0064 -> 0147: 191 classes appear, 103 vanish, the HUD is rebuilt): any Starsiege or
   "Earthsiege 3" build of spring 1998 (an E3 1998 build, a preview or magazine disc, a tech release after ATR 1).
2. **August 4 - September 17 1998** (0147 -> 0183: 81 classes appear) and **before January 21 1998** (the game as `ES3.exe`).
3. **January 9 - March 1999** (0263 -> demo: the switch back to the 1996 runtime): gold candidates, press or OEM builds; and any
   1.000-era exe that is not ours by sha256 (a localized first print, an OEM bundle, a 1.001 patch).
A cross-build table of strings is NOT needed for the builds we hold (we make it now); for a build only the archive holds, yes.
**Looked at and closed:** the ATR 2.1 update (archive N-010 answer, R050_FINDINGS §8): it patches 0147 into our atr2_19980803, no new rung (`RELEASE_BUILDS.md`); the archive found no other Starsiege build in any window (§8), and Loki's Tribes 2 for Linux is stripped (§9). Driver's Education '99 (`DMDGFX.DLL` debug, `EDSIM.DLL`): graphics and core classes only, which the
Tribes source covers; none of our no-source classes. The ATR 1 tag files (`*.strings.ttag`, Dynamix's tag definition text with
comments): 1,226 tags, 422 not in retail's `*.strings.cs`, nearly all data names (shapes, vehicles, missions), a few inspector
labels and trigger keys.

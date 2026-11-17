# Cross-build comparison: 1.004 (project exe) vs 1.003 (community install)

## The two builds
| | Starsiege_1004.exe (project file) | Starsiege.exe in C:\DynamixStarsiege |
|---|---|---|
| build string | Aug 13 1999 | Jun 7 1999 |
| version | 1.004r | 1.003r |
| sha256 | 59f6d94e…2e37 | 7dde1c9c…6c185b |
| functions found | 15,193 | 13,902 |

Both builds are **community-patched**, so neither is the untouched retail exe. The install's readme says 1.003 is the default "for compatibility" and keeps the patched 1.004 as an alternative. It lists fixes such as the Cin_HA crash, interior terrain crash, 5-minute crash, DDoS crash, Vista mouse, TGA textures, No-CD, the OpenGL hook and server crash immunity. Both PE timestamps are bogus.

## Matching method (`scripts/crossbuild_match.py outA outB out.csv`)
1. **vtable**: the same RTTI class with the same slot count gives the same slot.
2. **strings**: a unique, identical set of referenced strings.
3. **callee**: two matched callers that make the same number of calls; their callees are paired by position. Each pair is gated by `compatible()`: same strings, or no strings with size ratio ≥ 0.75, or ≥ 50% string overlap with size ratio ≥ 0.75. Repeated until stable.
4. **gap**: between consecutive matched anchors that are in the same order in both builds, the unmatched functions are paired in order. This only happens when both gaps hold the same number of functions and each pair's size ratio is ≥ 0.7.

Result: **8,789 pairs** (vtable 3,883, callee 2,892, gap 1,426, strings 588). This leaves 6,404 functions in 1.004 and 5,113 in 1.003 unmatched; many of these are tiny thunks or are cut differently by the function finder.

### Checks
- **Neighbour consistency**: 99.0–100% of the pairs in each method have the same address delta as their neighbours (±0x400).
- **memstar ground truth**: Nova/memstar (MIT, github.com/PlagueDog/memstar @ 8725ed86) has hand-made address pairs for both builds (`MultiPointer(name, v1000, v1002, v1003, v1004)`). There are 1,310 entries and 813 with both 1.003 and 1.004 values. 238 of those fall inside functions we paired:
  - 236 agree;
  - 2 disagree. In both cases memstar's 1.003 value is wrong: it lands mid-instruction. `ptrNavAtan2Call1` reuses its 1.004 address, and `WeaponDisplay_WeaponRollPitchError_FontTag` points 0x87 bytes before the real `mov edx,0x24a4b`, which sits inside our match.
- So the matches are heuristic but strongly supported. "same-size" vtable/callee pairs and gap pairs have no string evidence of their own.

## What 1.004 added (functions whose strings are absent from 1.003)
See `strings_new_in_1004.csv` (78 rows). The main items:
- **Version handshake**: `ESCSDelegate::onConnectionRequested` (`allowOldClients`, "Connect: request from v1.00%d client", "Client upgrade required… starsiegeplayers.com") and a new `ESCSDelegate::onConnectionAccepted` ("Accept: Server Version 1.00%d detected").
- **Anti-cheat**: new `Vehicle::onSimMessageEvent` 0x46DAE4 ("cheater kicked, vehicle definition id=%i (%s)").
- **Chat ignore**: `ignorePlayer` command (registered in `FearPlugin::init`), new 0x55E308 ("SYSTEM: ignoring chat from %d") and 0x55EF70 ("ignore '%s' (%d) ON/OFF").
- **Custom maps**: new `SimTerrain::onAdd` messages about map version mismatch and missing custom maps; `LS::flushTypes`, `LandScape::wrap`, `SimTed::loadMatList` changes.
- **Terrain detail and stats**: `initTerrainVars` (T2::… texture counters, screenError, farDistance, minSquareSize, devianceModifier, renderSimTerrain).
- **OpenGL**: ARB multitexture in `Surface::TextureCache::determineExtensions` (1.003 only has SGIS, plus the community string "GL_ARB_multitextureBOOGY"); extra glGetTexEnvfv thunks.
- **Misc**: `$hackfix::vehicleTurnEpsilon`, `$pref::maxWaveTime`, exec("datLoad.cs") / exec("defaultVehicles.cs") in host and main-menu delegates, the component Definition RTTI classes (Armor, Battery, Booster, … ThermalDiffuser), and the "Aug 13 1999" build date in `AboutDlg::windowProc`.

## memstar as a naming source
`memstar_multipointers.csv` lists every MultiPointer, and `memstar_function_pairs.csv` (128 rows) gives the containing functions in both builds. Most memstar pointers are patch sites inside functions, not function starts. At the 79 that are function starts, its names agree with ours where we already had one (CMDConsole::printf/addCommand/evaluate, Surface::TextureCache::*, GWWindow::*, Vehicle::onSimDamageEvent, etc.).

It adds hints for these `sub_`:

| address | hint |
|---|---|
| 0x56D4A0 | BitStream readInt |
| 0x46BE30 | cockpit shake |
| 0x487C6C | vehicle crouch input |
| 0x598BBC | vehicle world movement |
| 0x5FBED8 | mip blit |
| 0x51062C | HUD palette index |
| 0x542AC4 | join-map disable buttons |
| 0x540E44 | ready button loop |
| 0x46C070 | map view render |

These are memstar's nicknames for hook sites, so treat them as hints, not original names. memstar also holds 1.000 and 1.002 addresses for a few console functions (for example `fnDBEcho`), which shows those builds exist.

## Use
- Port names from 1.004 to 1.003 (or back): use `crossbuild_1004_1003.csv` (addr_A = 1.004, addr_B = 1.003).
- To diff a function, compare `text.asm` with `text1003.asm` at the paired addresses.

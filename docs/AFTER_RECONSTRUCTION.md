# After the reconstruction: material for improving the binary

**Owner, 2026-11-22:** "make sure to document anything that could be used after your primary goal, we will want to make
improvements to the binary to make it run better, more efficiently, or with less bugs after our reconstruction is complete."

This file collects that material. **Nothing in it is done now.** The proof of the reconstruction is an exe identical to retail
1.000; every fix makes the exe differ, so fixes wait until the owner says the reconstruction is complete (my reading of "after").
Rule for every session: when the work meets a bug, a community fix, a limit or a slow path, add it here (section 3) or to the
table it belongs to, with its source and its retail 1.000 address, and carry on. Names taken from community tools are hints.

## 1. What the state of the reconstruction means for a fix
- A function that is `matching` in `tables/match_status.csv` exists as C++ that compiles to retail's bytes: a fix can be made in
  the source and rebuilt. On 2026-11-22 that is 45.5% of the reconstructable code (`docs/STATUS.md`, figures).
- A function that is not reconstructed can only be patched at an address, the way the community's `mem.dll` does at run time.
- Suggestion, not decided: keep the identical build as it is and make the improved exe a second build target, so the proof stays.

## 2. Sources (what each holds, where it is, how far it is mapped to retail 1.000)
| source | where | what it offers | mapped to retail 1.000 |
|---|---|---|---|
| **Dynamix's own patches** 1.002, 1.003, 1.004 | `data/patches/out/`, `data/builds/` | the developers' own fixes after release: the first candidates | `tables/patch_1002_changed.csv` (506 functions the first patch changed), `tables/crossbuild_1004_1000.csv` (7,117 function pairs), `tables/class_diff_retail_1004.csv` (732 rows), `tables/strings_new_in_1004.csv` (78), `tables/differences_1999.csv` column `in_1004` (27 places where 1.004 has left the 1.000 form); scripts: `docs/PATCH_SCRIPT_CHANGES.md`. Tool: `scripts/diff_1004.py` |
| **Tribes source** (the shared engine files, later state) | `tribes/` (private) | where Tribes differs from retail 1.000 the later code may be a fix (or a Tribes-only change: read it) | `tables/differences_1999.csv` (182 rows, with evidence) |
| **memstar**, the community's run-time patch DLL (`mem.dll`, "Nova") | `data/github/PlagueDog_memstar` @ 8725ed8 (2026-08-09, 141 commits, MIT); older state `data/github/StarsiegePlayers_memstar` @ 9e5e9b6; PlagueDog's separate `memstar_1.004` (`data/github/PlagueDog_memstar_1.004` @ 38202bc, 2022-04-01, 4 commits; read 2026-11-24: 13 patches, 10 still in the 2026 memstar, 3 only here, see 3a) | crash fixes, bug fixes, compatibility with current Windows and GPUs, raised limits, HUD scaling, a mod loader; its commit log says what each change was for and what was rolled back | **`tables/memstar_sites_retail.csv`** (`scripts/memstar_sites.py`): 1,369 sites; 887 in code, 458 of them in a function with a retail partner (182 retail functions, 93 `matching`); 429 in 154 functions of 1.004 that have no retail partner yet; 480 data addresses (362 are the OpenGL driver's tables) |
| **Community exes** 1.003r, 1.004r | `data/archive/DynamixStarsiege/`; history in `github.com/StarsiegePlayers/ss-rerelease` | 1.004r is 1.004 with the "OpenGL Hooking Fix (Authored by surprising_steve)" of 2020-02-09: a 46-byte import change (`wglGetDefaultProcAddress` renamed `glGetTexLevelParameteriv`) | by address (`docs/CROSSBUILD_1003.md`, PROGRESS_LOG "46-byte post-release change") |
| **The 2021 community distribution** (SSP) | `ss-rerelease` (not cloned: 514 MB; exes and 9 of 11 DLLs held) | what the community put beside the exe to run it today: `dxwnd.dll`/`dxwplay.dll`, `glide2x.dll`, `dinput.dll`, `mem.dll`, Ogg music (`libogg`, `libvorbis`); the NSIS `installer`. None of these DLLs was examined | a list of what the exe does not do itself; not mapped |
| **The lab's results** | `tables/from_lab_engine_facts.csv` (353 rows), its `FINDINGS.md`; code readings in `docs/SCRIPT_FACTS_FROM_RECON.md` | faults and limits seen in the running game, with log lines | section 3; SCRIPT_FACTS §6, §7 |
| **Our own code readings** | `tables/differences_1999.csv`, `docs/BORLAND_QUIRKS.md`, `tables/functional.csv` | bugs visible in byte-exact code; what the 1996 compiler wastes (dead reloads, phantom stack space, spills): a current compiler removes those once the source is whole | by address |
| **Asserts** | the Tribes-based recon files; debug tool builds `dBshow.exe`, `picaTool.exe`, `VT.EXE` | retail has the developers' `AssertFatal`/`AssertWarn` checks compiled out. A build of the reconstructed source with them on (`-DDEBUG`; flag sets in `scripts/tool_compare.py` and `scripts/probes/tool_flags_sweep.py`) is a bug finder the developers themselves used | not applicable |
| **open-siege** | `data/github/StarsiegePlayers_open-siege` (a 2024-06 copy; upstream Open-Siege/Open-Siege is newer) | a script host hooked at `ConsoleEval` for 1.000, 1.002, 1.003, 1.004; readers for the file formats | 1.000: 0x5d3d00 (`console.cpp`, in the relink) |
| **Static recompilation** | `github.com/sp00nznet/earthsiege2-recomp` (MIT, 2026-11; built on `github.com/sp00nznet/pcrecomp`); README in `data/github/es2_readmes/` | EarthSiege 2 (Dynamix 1996, Borland C++ 5.0) lifted from its shipping exes to native C, no emulator; it says it reaches mission 1. A way to run the part of an exe that is not reconstructed on a current system; the tool chain handles Borland binaries | not tried on Starsiege |
| **Other Borland releases** | `github.com/earthsiege2/borland-cpp-ide` and the Internet Archive (`docs/TOOLCHAIN.md`); `github.com/earthsiege2/ghidra-borland-demangler` | later compilers (C++Builder 5, 6) to rebuild the finished source with a better optimizer than 5.02's; a Borland name demangler for Ghidra | not downloaded |
| **Server query and network** | `data/github/StarsiegePlayers_darkstar-query-go`; `TribesEngineNetworkingModel.doc` in `data/github/kingtomato_tribes.tools` | the master and game server query as the community reimplemented it; the developers' own paper on the engine's network model (for any work on net performance) | packet types: Tribes `netCSDelegate.h`; ping reply: `ESCSDelegate::getPingInfo` 0x45fdf8 |

## 3. Candidates noted so far
### 3a. From memstar (the bulk: read the table, these are the headings of `ExeFixes.cpp` and the commit log)
- **Only in PlagueDog's 2022 `memstar_1.004`** (not in the 2026 memstar; 1.004 addresses mapped by crossbuild pairs, retail bytes checked):
  `Opengl_widescreen` 1.004 0x64b74b (`OGLDevice::refreshResList` 0x645c70 +0x67: the resolution limits `cmp eax,0x280` and the width/height bounds);
  `Software_widescreen` 0x658032 (`GFXSoftwareDevice::EnumModesCallback` 0x63561c +0x42: max width `cmp eax,0x400` raised to 0x500);
  `Smooth_Mapview` 0x517a78 ("smooths the elevation rings on the satellite map": 8 bytes of float constants 96.0, 0.344 in unnamed 0x512b94, 1848 B,
  class run HudBaseCtrl/HudSimpleText/HudMapView: a lead that 0x512b94 draws the HudMapView terrain, guess).
Retail function in brackets where the site is mapped; an address without a name is a retail function not named yet.
- **Crash, found 2026-11-25 (lab FxStatic, R-046; ours):** a StaticShape whose used animation slot has duration 0.0 ends the
  server while the `.mis` loads: StaticShape::animationParamsChanged 0x451244 divides the sequence length by it (fdiv 0x4512ef,
  0xC000008E). Community maps hit it (Downtown.mis, IHI_HELL.mis). Fix: treat 0.0 as "the sequence's own length" (scale 1).
- **Crashes:** nav crash exploit on servers (`Parent__updateObject`); `atan2` for navs at invalid locations
  (`SimGui::HudMtrRadar::onRender`); no terrain; volumetric DML render (`PointArray::drawPoly`); invalid damage part for internal
  mounts (0x4e85f0); keymap editor; interior property apply under OpenGL; "No computer" (`Vehicle::announce`); WaitroomGUI to
  WaitroomGUI (0x53e3bc); map load (`GFXLightMapCache::release`); a vehicle with modded weapons from a server
  (`Weapon::vfunc_23`); loading vehicles client-side on a server; null pointers for undefined campaign maps (0x503a34, 0x53fdf4,
  0x53fe7c); high-resolution shadows; missing textures on structures.
- **Bugs:** player vehicle data cannot be changed through the tree or mission editor (`Vehicle::inspectWrite`); the
  `IDACTION_COLLISION_DETAIL` key binding (0x459218); chat control characters (`TextFormat::formatControlString`: the number
  part is not checked for digits); a memory leak in terrain rendering; recording against 1.004r (version check); `isFile` with
  quoted variables; the master server query (changed to "query the entire master server array").
- **Security:** script functions could reach files outside the game directory (fixed 2025-06); the nav crash exploit above; the
  2020 `mem.dll` in `ss-rerelease` is described as "DDoS and Vista Mouse FIx by NoFiX".
- **Compatibility:** registry opened with write access; the CD check; operating system checks; window style, z-order and the
  F10 system menu; obsolete `GL_SGIS_multitexture` calls; bitmap cache and indices on AMD GPUs; the `glGetTexLevelParameteriv`
  import "to add support for custom opengl32.dlls".
- **Limits and speed:** packet rate caps, vehicle net update caps, `remoteEval` buffers, `server::maxFileSize`, shadow map
  resolution, frame caps of the HUD damage displays, terrain mip detail.
- **Texture filtering (Nova/memstar `OpenGL.cpp`, snapshot 2026-08-09; owner 2026-11-24 named the Nova 0.5 mipmap changes):** a `glTexParameteri`
  import hook turns every mipmap min/mag filter into `GL_LINEAR_MIPMAP_LINEAR` (forced trilinear) and the sky overlays' `GL_NEAREST` into `GL_LINEAR`;
  the engine's own cache (gOGLTx, and Glide's TextureCache with `mipCap` 0x701a7c, `allowSubSampling` 0x701a80) is untouched. Glide side: resolutions only.
- **What the community rolled back (as useful as the fixes):** uncapped net sync ("Breaks Hercs when they shoot"); the Herc and
  Tank net update caps; a SimVolumetric fix ("causing massive fps loss"; re-enabled in 2025-11); dropping fade-event
  packets ("breaks recording and several other packet related events"); surface texture and bitmap caching; a chunked-bitmap fix.
- **Features, not fixes:** HUD scaling (134 sites), GUI scale and widescreen, ScriptGL, file downloads, fonts, gamepad, Glide.
Limits of the table: memstar's names are nicknames of hook sites; its addresses are for 1.004 (it dropped 1.003r in 2025-05);
two of its 1.003 values are known to be wrong (`docs/CROSSBUILD_1003.md`); a `CodePatch` with a literal address is taken as 1.004;
the heading column is the nearest comment above the site, found by a rule of thumb.

### 3b. From our own work and the lab
| what | where in retail 1.000 | source |
|---|---|---|
| `SimTerrain::calcIntensity` passes the local `root` uninitialised as the third argument of `findObject` | 0x570d58 | `tables/differences_1999.csv` |
| a fault at `setPilotId`, located in byte-exact `Vehicle::loadAIData` | `docs/SCRIPT_FACTS_FROM_RECON.md` §6 | lab run, R-018 |
| a joining client is dropped with "Could not verify Terrain" after one changed padding byte; the server says nothing | SCRIPT_FACTS §7 (the terrain CRC check) | lab run, R-018 (c) |
| `Control::getValue(c, x)` (any one-argument `Control::`/`TextList::Clear` command given two arguments) prints the usage line and then does the lookup and returns "True": a missing `break` after the usage print | SCRIPT_FACTS §8 (`Plugin::consoleCallback` 0x5c1584) | read 2026-11-22 (S-009) |
| dead text and code: "invalid action tag" in the InputConfig plugin's strings with no code that prints it; `Damage` 0x46375c builds a per-part "contains" text that nothing calls | SCRIPT_FACTS §3, §10 | read 2026-11-22 |
| `lzh_encode.py` (ours) writes one final zero byte the retail streams lack; the game's reader does not mind (for our tools, not the exe) | `scripts/mis_tool.py` `vehicle_put` | 2026-11-22 |
| phantom stack space and dead reloads in retail code (compiler, not source) | `ToolPlugin::FlistToolButtons` 0x5a17ac: frame 0x54 where the locals need 0x14; others in `docs/BORLAND_QUIRKS.md` | C10, C17 |
| script limits that end the server instead of failing the script: recursion past depth 200 (300 overflows the stack, 0xC00000FD); an `eval` text or a variable name of 4,096 characters or more (0xC0000005; 4,080 works). Arguments (256) and string length (2^24) were fine | evaluator, not located yet | lab Q41, `tables/from_lab_engine_facts.csv` (2026-11-22) |
| AI target choice: the velocity term reduces to the world-north part of the target's motion (rotated by the vehicle's matrix, then dotted with the same matrix's forward row); the bearing term uses sin, so dead astern scores like dead ahead; the pilot field `orderFreq` drives a timer nobody reads | 0x47dae4 (raw code), 0x47b0bc | SCRIPT_FACTS §13, L-010, 2026-11-22 |
| a client hangs (CPU near full, no console line) when the server makes a vehicle of an id the client never defined (server-side `newHerc` + dat script mid-mission); the server goes on | lab R-038 part 3, 1.003r client on a 1.000 server (`from_lab/FINDINGS.md` 2026-11-23); `SCRIPT_FACTS_FROM_RECON.md` §14 | 2026-11-23 |
| `if (isConsoleEnabled)` without parentheses in `ActionCoordinator::mapActions`: the address of the inline function is tested, which is always true, so the two keys meant for a console-enabled game (Ctrl-E easy camera, Ctrl-F fly camera) are mapped in every game (key names from the code's make codes, a reading; not seen in a game: lab R-047) | 0x45a5e8 (byte-exact, swapped), the communal 0x45afc8 | class run actcoord, 2026-11-23 |
| `messageBox` / `localMessageBox` of 255+ characters: `strncpy(message, text, 255)` into `char message[256]` leaves no terminator; the server's `strlen` runs past the heap block and the length is sent as a byte (`strlen mod 256`), so the box is whole or cut short by leftover heap bytes; fix: `message[255] = 0` after the copy | 0x41bb3c, 0x41bc94 (ServerPriorityMessageEvent ctor inline) | SCRIPT_FACTS §20; lab BoxRepeat, L-017 |
| access violation at 0x57a1fe (read of 0) on a Banshee join, once in three tries: `SimContainer::updateObject` 0x57a1b8 walks `object+0x68` for a container that holds the object and, finding none, calls `addObject` through a null container. Tribes has `AssertFatal(con, "No parent container")` there; retail 1.000 has no check. Chain: SimMovement::setPosition 0x586878 -> setTransform 0x586508 -> SimContainer::setBoundingBox 0x579e34; Starsiege callers 0x4760ac, 0x43d630, 0x437b6c, 0x487df0 (unnamed) | lab R-064 (2026-11-30; `from_lab/faults/1000_r064_banshee_join_fault_record.txt`), N-068; lead checked 0x57a1de-0x57a1fe with retdis.py | corrected 2026-12-02 (N-073): the root container holds every finite place (box +-1.0E30, `simContainer.cpp` exact), so the box had a NaN or a value beyond 1.0E30. The chain is the drop-point placement 0x487df0 -> Flyer::processEvent 0x437b6c -> 0x43d630 -> setPosition; 0x487df0 tests the answer of the drop point's SimObjectTransformQuery at 0x487f28 and does nothing with it, so a member that does not answer gives an unset transform (reading, no run). Fix later: use the query's result in the placement, and a null check in updateObject |
- 2026-11-27 (mission-brief file, retail 0x552c48, the `MissionBriefEcho` command; exact in the relink): the line " CinematicSmk: %s"
  tests the info block's `endCinematicSmk` field (+0x44) and prints `endCinematicRec` (+0x40), so it shows the recording's name, or
  nothing, never the Smacker file's. The same command spells "PrimaryObjetive" and "SecondaryObjetive". Collected only, not fixed.
- **Frame rate: waits in the frame loop (lead, 2026-11-27; owner: "less than 20 fps on only 8% cpu load").** Every call to a wait import
  in retail 1.000 (PE import scan): `Sleep` at 0x62850a and 0x58edf3 (`Sleep(0)`, a yield), `MsgWaitForMultipleObjects` at 0x401f75/0x401fd8
  (the message loop: only with `$CmdLineServer` or when the window is not in the foreground, timeout `[this+8]`) and 0x56a37a,
  `WaitForSingleObject` 0x55dc6c/0x55dc9a/0x5add49, `SwapBuffers` 0x646cb6 (OpenGL). No `timeBeginPeriod` import: every `Sleep(n)` lasts at
  least one timer tick (15.6 ms by default; since Windows 10 2004 another program's timer setting no longer shortens it).
  **Candidate: `Glide::Surface::flip`** (0x628508-0x628517, the same code as Tribes `darkstar/Dgfx/code/glidesfc.cpp` 1598-1607):
  `while (numPendingFlips() > 1) Sleep(10);` then `grSstIdle()` (CPU waits until the card is idle) and `grBufferSwap($pref::waitForVSync)`.
  Under a Glide wrapper each pending-flip report costs a full tick, and `grSstIdle` removes CPU/GPU overlap. memstar touches none of
  these sites (grep of `data/github/PlagueDog_memstar`). Not measured in game yet; the OpenGL path has no sleep (vsync only).
  Owner, same day: slow on every renderer; his PC has 16 threads, so one busy thread is 6.25% and "8%" is the single-threaded game at its
  ceiling; and the game was made for one 200-400 MHz core, so 50 ms of honest work per frame is not credible on a core 50-100 times
  faster: the thread waits or spins outside the game's own work. Ruled out by reading: the engine clock (`timer.cpp`, swapped:
  QueryPerformanceCounter as a double, no CPU-speed delay loop), CD audio (`redbookPlugin.cpp` startFrame/endFrame are empty; MCI is
  event-driven), no joystick polling import in winmm. Decided by stacks of the busy thread (R-060 to the lab), not by more reading.
  **Measured (lab, R-060, 2026-11-27; medians re-computed here from `from_lab/r060/counters_r060_auto*.csv`):** retail 1.000 client,
  empty flat map, standing, DxWnd window: 13.47 fps OpenGL vsync on, 13.27 vsync off, 12.58 Glide (nGlide); the process 95.7 / 97.4 /
  97.5 % of ONE core, split over three threads (70 %, 15-17 %, 11-12 %; the rest 0), 16 cores together 10-17 %. So: not a Sleep wait
  (it would show low CPU), and the Glide flip loop is not the limit (OpenGL, which has no Sleep, is as slow); the game is one serial
  core's worth of work or spinning. The two smaller threads are probably the driver's or DxWnd's (their IDs are not mapped yet).
  Owner: zooming in raises fps "massively": the cost scales with what is drawn (terrain/visibility or the draw path), not a fixed
  wait.
  **Stacks (lab, R-060 (6), a wpr trace by the owner's UAC click; mapped here, `docs/FRAME_PROFILE_R060.md`,
  `scripts/sample_stacks.py`):** the 70 % thread and the 11 % thread are AMD's OpenGL driver's own (`atioglxx.dll`, no exe frame); the
  game's thread is 21 %, of it a third in the exe. Of a 74 ms frame about 5 ms is the game's own code. The game's calls into the driver:
  `glBindTexture` from TextureCache::setTexture 0x62c645 and setLightmap 0x62c6db (22 % of the game's thread), `glVertex4fv`, `glBegin`,
  `glBlendFunc` 0x630891/0x630969, all under `OpenGL::EmitPoly2Pass` 0x630674 (30 % inclusive), called per terrain square by
  `GridRender::drawSquareOGL` 0x5e7810 (22 %). **Why two passes:** Tribes `gOGLTx.cpp` 114-115 has
  `sm_pMultiTextureExtStringARB = "GL_ARB_multitextureBOOGY"` and `...SGI = "GL_SGIS_multitexture"`, and retail holds both strings:
  the ARB path was disabled by the developers and the SGIS extension is not listed by present-day drivers, so
  `supportsSGIMultiTexture()` is false and `EmitPoly2Pass` (gOGLFn.cpp 569-641) takes its else branch: bind texture, blend ONE/ZERO,
  fan; bind lightmap, blend ZERO/SRC_COLOR, fan again: two texture changes and two draws per polygon, nothing batched.
  **Candidates for after the reconstruction (none applied):** (a) the multitexture path on ARB_multitexture (the SGIS calls map one to
  one: `glMultiTexCoord2fvARB`, `glActiveTextureARB`; halves the draws and removes the per-polygon rebind when texture and lightmap sit
  on two units); (b) batching terrain squares by texture / vertex arrays; (c) outside the exe: another OpenGL implementation beside it
  (a wrapper), the owner's decision.
  **R-061 answered (lab, 2026-11-28; `from_lab/r061/README.md`):** the frame time follows the terrain polygons drawn, about 6-7 us a
  polygon on the lab PC, whatever sets the number: SCENERY DETAIL (`$pref::sceneryDetail`) 0 = 358 polygons, 268-312 fps; 0.4 and 1 =
  12,016 polygons, 11-13 fps; zoomed 4,302 polygons, 27-33 fps. AMD's driver thread is the busy one at every setting (55-69 % of a
  core). R-060's "Glide" run was really OpenGL (the pref set by script at the main menu does not switch); a real Glide start (pref in
  `defaultPrefs.cs`, nGlide) draws a frame every 1.1 s and stops after 9-10. Software renderer 50 fps. No run is possible without DxWnd.
  `$Console::updateMetrics = true` turns on `$GridMetrics::VisibleSquares`/`RenderedPolys`. Bug met: `getObjectId("MissionGroup\\world\\terrain")`
  froze the joined 1.000 client twice (lab LN-022). **R-062 answered:** Mesa3D 26.3.1 `opengl32.dll` lacks only `wglGetDefaultProcAddress`
  for 1.000 (gl_exports_check FAIL); beside the 1.003r client it takes about a third off the frame time (10.4 -> 14-15 fps on D3D12 or
  zink), not the factor 20 that fewer terrain polygons give. **Reading:** the per-polygon path (two draws a polygon, above) is the cost;
  (a)/(b) in the exe matter more than any drop-in DLL. MapLag (b), same day: 0-24 fighting AI changed the client's fps by nothing measurable.
  **Drop-in trial (owner, 2026-11-27: "A drop in fix would be ideal, sure."; he has seen the game "much higher on an ancient and quite
  weak for the time pc"):** R-062 to the lab (Mesa3D beside the test client), R-063 to the archive (what the community used). What a
  drop-in DLL needs: `initLoader` (glLoader.cpp, relinked; retail 0x633158-) loads `opengl32.dll`/`glu32.dll` by bare name and returns
  false at the first of 360 + 2 names that `GetProcAddress` does not find (the AssertISV there is commented out "//BWA": no message,
  just no OpenGL). `wglGetDefaultProcAddress` is the name custom DLLs lack; memstar renames the string to another 24-character export
  in 1.003/1.004 (`OpenGLFixes.cpp` 97-99, no 1.000 address). Check a DLL with `scripts/gl_exports_check.py`
  (`tables/gl_required_exports.csv`). Candidate outside the exe if the trial pays: a forwarding `opengl32.dll` for 1.000 that adds
  the name (Borland can build it); and one that also lists `GL_SGIS_multitexture` and maps its two calls to the ARB ones would turn
  the one-pass path on without touching the exe.
- 2026-11-29 (the lab, LN-027): after `missionEndConditionMet()` on retail 1.000 the sim clock restarted at 0 and ran about 2.5 times
  faster than the wall clock until the player's next drop (120 sim s in 47-49 wall s, two runs, one map; mission 1 before the first drop ran
  1:1), so a `schedule()` from `onMissionLoad()` of a later mission fires early in wall time. Cause not looked at (second load, the joined
  player in the wait room, or the empty world); where in the code: not looked at either.

## 4. Not looked at yet (for whoever starts this work)
- The 429 memstar code sites in 1.004 functions without a retail partner (the largest: 0x519080 and 0x51db08, HUD scaling).
- The data addresses of memstar (480): no 1.004-to-1.000 data map exists.
- What `mem.dll` replaces at load time besides its patches (the allocator: SCRIPT_FACTS, "MemStar").
- The two `mem.dll` builds in `ss-rerelease` we do not hold, and the `dinput.dll` there.
- **SSPDEV builds (R-051, held 2026-11-24, `data/inbox_picks/r-051/`, rows in `tables/evidence_inbox.csv`; not run):** `Starsiege_4GB.exe`
  is the Aug 1999 Action Pack 1.004 exe with 4 bytes changed: PE characteristics 0x818e -> 0x81ae (LARGE_ADDRESS_AWARE, 0x20) and the
  PE checksum set (0x380506); nothing else. The two `mem.dll` (MSVC 14.29, CodeView debug directory) are dated the day of memstar
  commits `1c40eaf` (2025-09-28, 780,800 B) and `ed633e7` (2026-01-28, 815,616 B) in `data/github/PlagueDog_memstar`: their source is
  held. `winmm.dll` (2024), `dxwplay.dll` (2021), `glide2x.dll` (2003) are MSVC wrappers, not examined.
- **sierrahelp.com installer exe (R-063, 2026-11-28, `data/inbox_picks/from_archive/r063/Starsiege_sierrahelp_2014.exe`, `f2c5fcef...`; not run):**
  the Aug 1999 Action Pack 1.004 exe, `.text`/`.data`/`.reloc` byte-identical; the import `WINMM.dll` renamed `_INMM.dll` with its
  `aux*`, `mci*` and `mixer*` names as `_ux*`, `_ci*`, `_ixer*` (13 bytes: a CD-audio emulator hook, the "CD music" of the installer),
  and `.rsrc` rebuilt by a resource editor (new icon set with a 256x256 icon; menus and dialogs re-encoded; no manifest). Its `mem.dll`
  (3,072 B, `aafddfef...`) is `Starsiege_VistaFix.dll` of 2007 (MSVC 8; exports MS_Malloc/Free/Calloc/Realloc; SetWindowsHookExW,
  VirtualProtect), the same file as held `data/patches/starsiegevistafix_rev1.zip`. A player's report that this installer leaves an
  `OPENGL32.dll` (1 fps): the file is not among its 150 members, so an install step makes it; not looked for.
- Upstream Open-Siege after 2024-06.
- 2026-11-25 (owner's phone drop, archive `_contributed/user-phone/Download/`): `mem-dll_2021-08-05_Release.zip` (mem.dll 361,984 B, a release
  we had not seen: compare its patch sites with `tables/memstar_sites_retail.csv`), `ss-openglide.zip` (OpenGlide source, a Glide 2 wrapper),
  and `SSPDEV26-29.zip` (a community pack carrying its own mem.dll 862,720 B, dxwrapper, glide2x, dinput).
- 2026-11-26 (S-026 answer, `SCRIPT_FACTS_FROM_RECON.md` §19): the first-start detail preset (SplashDelegate 0x537ea8, CPU table 0x6c4468)
  has no row above 450 MHz: a faster CPU runs `exec(prefs0);` and gets no preset. Every modern CPU hits it; a fix would cap at prefs333.
  The measurement assumes a fixed clock (a power-saving CPU may measure low). Not tested in the game.
- 2026-11-26 (lab R-033 (a), `from_lab/r033/README.md`, run `_flyer1000_auto_2`): a retail 1.000 dedicated server exited with
  0xC0000005 when the client pressed JOIN GAME a second time with a Banshee `.veh` (computer 801, weapons 10, 11); once in three runs of
  the same file, cause not looked at. A player Flyer is a path no shipped script reaches, so it may hold untested code.
- 2026-11-27 (class run inputconfigp, `recon/notes/reports/inputconfigp_2026-11-27.md`; destructor checked in the retail Ghidra export):
  `Database::~Database` 0x40f188 walks and frees only the chain at +0x4c, the first of the 256 hash buckets (`Entry *table[256]`, object
  size 0x44c by the run's layout); entries left in the other 255 buckets at destruction are not freed. Whether anything is left there
  at that time (`Database::release` 0x40f2cc may empty it first) was not looked at.
- 2026-11-28 (a player's report, N-034): the Bayes-net editor `BayWatch` (0x6a2d60) is still reachable in the shipped game through
  `Turret::onSimMessageEvent` 0x443778 (message 0 to a turret). Nova removes that guard at startup and relies on a script line to put
  it back; a build after the reconstruction could drop the hook or make it a console command.
- 2026-11-29 (the lab, LN-027): on retail 1.000, after `missionEndConditionMet()` the next mission's sim clock restarts at 0 and runs
  about 2.5 times faster than the wall clock until a player drops (a `schedule(..., 120)` from `onMissionLoad` ran after 47 s).
  Cause not looked at here (second load, wait room, or empty world); two runs, one map.
- 2026-12-01 (143rd): `newReactor`'s Meltdown column is read with `atoi` and then converted to float (DatPlugin 0x416f3a..0x416f52,
  record +0xc0), so the fractional values in the 1999 datReactor.cs (337.5, 382.5, 491.25) lose their fraction. Found by
  `scripts/datcs_columns.py` (row kind `float(int)`); not checked whether the game uses the value.
- **A limit: a vehicle's turn rate is capped at 100 degrees (1.7453293 rad)** at all 21 places that compute it (AI pilot, Tank, Herc; retail
  1.000, the nine literals listed in EXCHANGE_NOTES N-076), whatever `hercRot` / `TankRot` / `droneRot` ask for. Found 2026-12-02 by
  `scripts/probes/double_loads.py 0x204`; not checked whether stock data reaches the cap.

# Survey proj (Projectile) 0x448810-0x44f2fc, 2026-12-05

28 unstarted functions, 18272 B (open_functions.py). Measured with try_func.py strict, then -S. Names are guesses (0.2-0.4).

| addr | size | name | state | strict | -S | file | note |
|---|---|---|---|---|---|---|---|
| 0x448810 | 264 | Projectile ctor | unwritten | | | | only declared in weaponArray_ug1.cpp (caller); ctor request open in hdr1b2 report; C30 EH ctor |
| 0x448918 | 256 | ctor (2nd) | unwritten | | | | not worked (we_proj, wa) |
| 0x448a18 | 152 | ctor (3rd) | unwritten | | | | as above |
| 0x448c58 | 144 | Projectile::~Projectile | unwritten | | | | dtor, C30 |
| 0x448e5c | 1244 | vfunc55 (first-start setup) | draft_diff | 89.2 | 99.1 | projectile_ve1.cpp | register diff; bf_proj_a |
| 0x449710 | 220 | accelerate | draft_diff | 89.7 | 97.4 | projectile.cpp | register |
| 0x44998c | 484 | kill | draft_diff | 83.8 | 89.0 | projectile_rd2.cpp | wf_proj_a |
| 0x449b70 | 2232 | move (slot 59) | unwritten | | | | NOT WORKED (cap); fresh |
| 0x44a5d0 | 96 | startFade | draft_diff | 69.1 | 90.9 | projectile.cpp | t in ecx/data in eax; 6 spellings + permuter, no gain |
| 0x44a8c8 | 2356 | tick | unwritten | | | | NOT WORKED (cap) |
| 0x44b1fc | 956 | terrain/grid collision | unwritten | | | | calls SimTerrain::getSurfaceInfo, GridCollision ctor/collide |
| 0x44b5b8 | 408 | onHit | draft_diff | 72.7 | 89.9 | projectile_ud2.cpp | frame 4 B off, dead local at -0x10; projectile_q4.cpp is a 2nd draft 80.3 / 83.2 |
| 0x44b750 | 668 | probeSphere | draft_diff | 93.6 | 96.4 | projectile_ud1.cpp | box-copy pointer register |
| 0x44bc58 | 228 | projCollide | draft_diff | 92.2 | 92.2 | projectile_z1.cpp | status scan said unwritten; draft exists, 224 B vs 228 B |
| 0x44bfc8 | 1564 | ssApplyRadiusDamage | unwritten | | | | only a prototype in projectile_re2.cpp; NOT WORKED |
| 0x44c5e4 | 316 | hitTarget | draft_diff | 99.4 | 99.4 | projectile_w1.cpp | 319 B vs 315 B, shape diff, not a register |
| 0x44c720 | 284 | sub_44c720 (explosion visible test) | draft_diff | 88.8 | REGISTERS-ONLY (100.0) | projectile_w2.cpp | no row in functional.csv: eligible to record functional |
| 0x44c83c | 916 | spawnExplosion (slot 60) | unwritten | | | | NOT WORKED |
| 0x44cc60 | 768 | onAdd | draft_diff | 90.8 | 96.6 | projectile_ue2.cpp | needs several unnamed callees |
| 0x44deb0 | 1692 | writeInitialPacket | draft_diff | 67.7 | 81.1 | projectile_vf2.cpp | first draft from Ghidra |
| 0x44e54c | 1972 | readInitialPacket | unwritten | | | | NOT WORKED; mirror of the 0x44deb0 draft |
| 0x44eee0 | 524 | scoreTarget | draft_diff | 43.1 | 82.8 | projectile_w3.cpp | slot order |
| 0x44f0ec | 84 | static ctor of Projectile::t | unwritten | | | | C30 (delinked part) |
| 0x44f140 | 72 | static dtor of t | unwritten | | | | C30 |
| 0x44f188 | 304 | RTTI type descriptors | not_code | | | | headers name it "type descriptor 0x44f188: Projectile" |
| 0x44f2b8 | 32 | small | unwritten | | | | tail, with the Persistent pair |
| 0x44f2d8 | 28 | TaggedClass<Projectile> vfunc_1 | unwritten | | | | twin: other TaggedClass instances |
| 0x44f2f4 | 8 | TaggedClass<Projectile> vfunc_2 | unwritten | | | | 8-byte form |

Counts: unwritten 14 (about 8,900 B counting 0x44f0ec/0x44f140), draft_diff 13, not_code 1. No draft is same-shape, none is functional by the table. The 40 swapped functions between the holes (9100 B) are the swapped projectile_* partial files; every hole is unstarted bytes.

## Next units
1. move 0x449b70 + tick 0x44a8c8 + 0x44b1fc, 5544 B, fresh_write. Needs projectile_ve.h merged into projectile_p.h first (members for image at +0x228, light at +0x2bc).
2. ssApplyRadiusDamage 0x44bfc8 + spawnExplosion 0x44c83c + readInitialPacket 0x44e54c, 4452 B, fresh_write (the last mirrors the vf2 draft).
3. Drafts 0x448e5c, 0x449710, 0x44998c, 0x44a5d0, 0x44b5b8, 0x44b750, 0x44bc58, 0x44c5e4, 0x44cc60, 0x44deb0, 0x44eee0, 6648 B, spelling_round (most -S 90+; vfunc55, probeSphere, w1, z1 are closest).
4. Ctors/dtor 0x448810/0x448918/0x448a18/0x448c58 and static ctor/dtor 0x44f0ec/0x44f140 plus tail 0x44f2b8/0x44f2d8/0x44f2f4, 1,048 B, model_first (C30 EH/static model; ctor declaration needs a header request).
5. 0x44c720, 284 B, swap_ready: -S 100.0% REGISTERS-ONLY, record as functional.

## Stale records
- open_functions.py state: 0x44bc58 says unwritten but projectile_z1.cpp holds a 92.2% draft; 0x44c720 says draft via esBeamRenderImage_p11.cpp (that file only calls it).
- class_runs rows "NOT WORKED" for 0x449b70, 0x44a8c8, 0x44b1fc, 0x44bfc8, 0x44c83c, 0x44e54c still hold: nothing was written since.
- projectile_ud2.cpp head says 72.7% strict: measured 72.7% (current). projectile_ud1 93.6/96.4: current.
- projectile_q1.cpp swapped (4487dc) while findDef callers still name sub_4487dc; not in this window.

## Not covered
Nothing in the window was skipped. Records for 0x44f2b8/0x44f2d8 twins not researched. 0x44f188 not_code taken from the header comment, not re-measured.

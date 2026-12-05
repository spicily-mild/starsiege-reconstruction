# Survey hercf 2026-12-05 (0x49a8f4-0x4a1624, ESPluginInstance and WeaponArrayMountEvent rows)

Measured with try_func strict and -S on the three drafts in herc_p1.cpp (herc_p1.new.cpp, herc_p1.new2.cpp give the same). 45 rows, 21308 B.

Block: the queue label 'blocked' (class_queue.py RELABEL) is the Herc float file 0x49c4c4-0x4a1bfc, class_runs row 3: 'none, untouched, about 22 KB'. It is not a blocker as such: nothing was written. Real blocks are only the turn-rate inline at 0x49d1fc, 0x49feb0, 0x4a11ec (blockers.csv).

| addr | size | state | measure | note |
|--|--|--|--|--|
| 0x49a8f4 | 104 | unwritten | - | Weapon/ESPlugin tail, not Herc: per head comment the TaggedClass<WeaponArrayMountEvent> dtor-area; fresh, near Weapon files |
| 0x49a95c | 124 | unwritten | - | ESPluginInstance render (head comment); belongs to Weapon file tail; fresh |
| 0x49aacc | 56 | draft_diff | 38.3 / -S 72.3 | herc_p1.cpp findDef; retail indexes without strength reduction; stop rule (5 spellings) |
| 0x49ab04 | 668 | unwritten | - | Herc::reset, named not written in head comment; fresh |
| 0x49ada0 | 84 | draft_diff | 97.6 / -S 97.6 | herc_p1.cpp default ctor; retail takes address of empty-ctor member at +0xb6c; shape |
| 0x49adf4 | 164 | draft_diff | 83.5 / -S 92.3 | herc_p1.cpp ctor(int,int); loop not reduced as retail; findDef same |
| 0x49c5b0 | 636 | unwritten | - | ESPluginInstance ctors per head comment, other 1999 file; fresh |
| 0x49c82c | 708 | unwritten | - | fresh; no body in any recon file |
| 0x49caf0 | 544 | unwritten | - | fresh; no body in any recon file |
| 0x49cd10 | 1192 | unwritten | - | fresh; no body in any recon file |
| 0x49d1b8 | 68 | unwritten | - | fresh; no body in any recon file |
| 0x49d1fc | 1060 | unwritten | - | blocked: Vehicle turn-rate inline (blockers.csv row 2182 bytes, 99 spellings); Tank twin 0x43372c |
| 0x49d620 | 2228 | unwritten | - | 2228 B; calls Vehicle::getFactor, Tank twin near 0x433d9c; fresh |
| 0x49ded4 | 856 | unwritten | - | only extern stand-in sub_49ded4 in herc_qa (W-067); camera-mount event handler |
| 0x49e22c | 1160 | unwritten | - | fresh; no body in any recon file |
| 0x49e6b4 | 524 | unwritten | - | fresh; no body in any recon file |
| 0x49e8c0 | 584 | unwritten | - | fresh; no body in any recon file |
| 0x49eb08 | 1204 | unwritten | - | fresh; no body in any recon file |
| 0x49f0b0 | 264 | unwritten | - | fresh; no body in any recon file |
| 0x49f1b8 | 80 | unwritten | - | fresh; no body in any recon file |
| 0x49f208 | 308 | unwritten | - | fresh; no body in any recon file |
| 0x49f33c | 140 | unwritten | - | fresh; no body in any recon file |
| 0x49f3c8 | 112 | unwritten | - | fresh; no body in any recon file |
| 0x49f438 | 232 | unwritten | - | only extern stand-in sub_49f438 in herc_qd (setMode); state block |
| 0x49f520 | 424 | unwritten | - | fresh; no body in any recon file |
| 0x49f6c8 | 156 | unwritten | - | fresh; no body in any recon file |
| 0x49f764 | 84 | unwritten | - | fresh; no body in any recon file |
| 0x49f7b8 | 28 | unwritten | - | fresh; no body in any recon file |
| 0x49f7d4 | 224 | unwritten | - | fresh; no body in any recon file |
| 0x49f8b4 | 672 | unwritten | - | fresh; no body in any recon file |
| 0x49fb54 | 56 | unwritten | - | fresh; no body in any recon file |
| 0x49fb8c | 56 | unwritten | - | fresh; no body in any recon file |
| 0x49fbc4 | 56 | unwritten | - | fresh; no body in any recon file |
| 0x49fbfc | 692 | unwritten | - | fresh; no body in any recon file |
| 0x49feb0 | 1044 | unwritten | - | blocked: turn-rate inline site; Tank twin 0x4338c8 |
| 0x4a02c4 | 1072 | unwritten | - | fresh; no body in any recon file |
| 0x4a06f4 | 916 | unwritten | - | fresh; no body in any recon file |
| 0x4a0b7c | 520 | unwritten | - | fresh; no body in any recon file |
| 0x4a0d84 | 156 | unwritten | - | fresh; no body in any recon file |
| 0x4a0e20 | 108 | unwritten | - | fresh; no body in any recon file |
| 0x4a0e8c | 696 | unwritten | - | fresh; no body in any recon file |
| 0x4a1144 | 56 | unwritten | - | fresh; no body in any recon file |
| 0x4a117c | 56 | unwritten | - | fresh; no body in any recon file |
| 0x4a11b4 | 56 | unwritten | - | fresh; no body in any recon file |
| 0x4a11ec | 1080 | unwritten | - | blocked: turn-rate inline site |

## Next units
1. fresh_write 0x49c5b0-0x4a0e8c float code (about 17 KB, unwritten), by 0x49c82c..0x4a0e8c, no strings; Tank twins give leads.
2. model_first 0x49d1fc, 0x49feb0, 0x4a11ec (3184 B): turn-rate inline blocker.
3. spelling_round 0x49aacc/0x49ada0/0x49adf4 (304 B): stop rule reached (findDef 38.3 strict); park.
4. fresh_write 0x49ab04 (668 B) Herc::reset.

## Stale records
class_runs row 3 'none, untouched' is mostly right for 0x49c4c4-0x4a1bfc; 0x49aacc..0x49adf4 drafts exist in herc_p1.cpp.

## Not covered
Tank twins per function not researched; 0x49a8f4/0x49a95c ownership by Weapon tail not verified further.

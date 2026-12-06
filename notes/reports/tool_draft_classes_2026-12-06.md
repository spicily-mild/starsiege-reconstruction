# scripts/draft_classes.py (2026-12-06, two rounds)

What it does: classes the WHOLE diff of each draft against retail 1.000 (exact / slot[frame|order] / register[swap|local] / order[block|local] /
copies / const / structure[copies+const]) with its distance in instructions (d0/d1/d2 at strict, -s, -S), from `funcdiff --json`, aligned with difflib.
Usage: `python3 -I scripts/draft_classes.py` (the 401 draft_diff rows -> tables/draft_classes.csv), `--functional`, `--list CSV`, `--one SRC SYMBOL 0xADDR`, `--no-compile`.
Objects cached under $SS_WORK/dc (key = source path + mtime; headers not in the key). Run with SS_WORK=work/t190/draft_classes.

## Gate (round 2 of 2)
(1) tables/functional.csv, reasons naming register/slot/frame/-S/-s: 66 rows. 29 register or slot. Of 37 others, by hand with funcdiff: 34 exact now
(33 reasons say "byte-equal ... apart from relocations (... -S 100%)", loose wording; 0x4f3a20 stale, file swapped); 0x48f5f0 and 0x4ad0c8 order (their
reasons name an order of two loads / a len load); 0x44c720 the record is contradicted (reason: REGISTERS-ONLY strict 88.8%; file projectile_w2.cpp now gives
Projectile::hitTarget 12.0%). Tool wrong: round 1 one (0x5a0f18, see Findings 1), round 2 none: 0 of 66. PASSED (limit 5%).
(2) tables/blockers.csv, first 12 open rows with an unambiguous kind and a draft (blockers row index, addr, text kind -> tool class):
0 0x556b4c register (this/slot swapped) -> register local; 2 0x5a0f18 frame -> slot frame (round 1: structure); 3 0x65e618 frame -> slot frame;
4 0x4f830c "registers and spills" -> structure (d0/d1/d2 14/13/6) MISS; 8 0x4a33c0 register (esi) -> register local; 12 0x47b56c aiTick -S identical -> register local;
68 0x46c7dc order (xor hoisted) -> order local; 76 0x4192dc register (ebx/ecx roles) -> register local; 85 0x4bf000 "spills the colour to a stack temp" -> structure (20/4/5) MISS;
90 0x429e54 register (zero-register order) -> register local; 109 0x531650 register (edx vs eax) -> register local; 111 0x53bc08 mov ebp,eax copy -> copies.
Round 1 9 of 12, round 2 10 of 12 (needed 10): PASSED at the limit. Skipped as ambiguous or mixed: rows 22, 39, 48, 49, 54, 57, 64, 73, 81-83, 101, 103, 104, 108.
Reproduce: `SS_WORK=work/t190/draft_classes python3 -I scripts/draft_classes.py --functional` (table work/t190/draft_classes/dc/functional_classes.csv).

## Result over the draft rows (default run, 380 of 401 classed)
exact 6 (6,444 B) / slot 7 (5,752 B) / register 27 (14,256 B) / order 31 (13,604 B) / copies 17 (6,216 B) / const 0 / structure 292 (288,053 B; median d2 19).
register: 3 swap, 24 local. 44 symbols found by sym_by=best, 336 by name.
Left out (last output line): 21 input rows: not-an-existing-cpp 18 (text drafts, one empty file), no-symbol 3; best-by-size candidates not tried (beyond 6 nearest): 53.
Not seen by the tool: call/jump targets and registers inside call or jump operands (funcdiff normalises them), header changes since a cached object.

## Findings
1. funcdiff bug: a function ending `ret N` (N < 256, bytes c2 NN 00): the padding strip removes the 00 on the compiled side, so it shows `(bad) db 0xc2`, `(bad) db 0xN` against retail `ret N`. ToolPlugin::tbarCallback 0x5a0f18 reads 98.4% -S and its functional.csv row says "-S identical". The tool drops that tail; funcdiff itself is untouched. Show: `.venv/bin/python -I scripts/funcdiff.py OBJ tbarCallback 0x5a0f18 244 -S`.
2. Drafts that class exact now (place them): 0x44bc58 projCollide (projectile_z1.cpp), 0x45cecc ESCSDelegate::sendConnectInfo, 0x46eed0 Vehicle::getUpdatePriority (vehicle_m3.cpp; the file changed during the run, round 1 said order), 0x523b24 HudMtrIntDamage::onAdd, 0x5319b0 HostDelegate::buildVehicleButtons, 0x531df0 buildItemButtons. 0x44bc58 is exact only through the `ret N` tail fix (round 1: structure); check it strict with funcdiff before placing.
3. Record contradicted: functional.csv 0x44c720 (REGISTERS-ONLY strict 88.8%) against projectile_w2.cpp now: `python3 -I scripts/draft_classes.py --one recon/program/code/projectile_w2.cpp @Projectile@hitTarget\$qqrp7ProjHit 0x44c720` (12.0%).
4. Stale/loose functional.csv reasons: 33 PlayerManager rows say "-S 100%" but are strict exact; 0x4f3a20 is exact (file swapped).
5. Ten nearest non-exact per class (addr name size d0/d1/d2) are in the top of each class in tables/draft_classes.csv (sorted by d2, d1, d0); nearest register: 0x4f0a20 (1/1/0), 0x4692b0, 0x4f09ec, 0x525d5c, 0x4dae0c (2/2/0), 0x4658a4 (7/2/0); nearest copies: 0x54bf24 (1/1/1), 0x474d98, 0x4973b0, 0x53bc08; nearest order: 0x426ca4, 0x4270b8, 0x477b68, 0x477be0, 0x4df01c, 0x509690 (2/2/2); slot: 0x4788c4, 0x478bb0 (6/0/0), 0x465e34, 0x4786fc, 0x4789c8.
6. const found nothing in 380 rows: a one-instruction number difference lands in structure with d2=1 (e.g. 0x42ed88 Tank::Tank, 0x4701c4, 0x49ada0, 0x53c6f8, 0x54b7c8) when it is a different operand shape.

## Friction
- Two other builders and the lead edit sources during a run: cache key by mtime made rows change class between rounds (getUpdatePriority).
- functional.csv has no name or size column; names come from function_names_master/recon, sizes from calibrate.retail_sizes (0x5a0f18: 244 vs funcdiff 241).
- No way to hand funcdiff a pre-resolved symbol list: every row is one funcdiff process (about 1 s).
- Register-swap detection had to skip the saved-register pushes/pops (they keep their order whoever holds what): round 1 called every function "local".

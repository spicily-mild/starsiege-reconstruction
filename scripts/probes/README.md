# Probe scripts (kept for possible future use; thirteenth session, 2026-11-19)

Session-made experiment harnesses. They work but are not general tools: several have the target hard-coded. Keep them for the next
register-allocation or stack-layout puzzle; promote one to `scripts/` (with a usage docstring) when it is needed a third time.
Run from the repo root. Each restores the recon file it edits.

| file | what it does | hard-coded |
|---|---|---|
| `rank_fillers.py CASES USES [REPS] [REPLFILE]` | rebuilds `PlayerManager::processEvent` with only the chosen switch cases plus filler cases (a `PlayerRep *v` with N uses each) and prints which fillers and which probe variables got registers: measures a variable's weight in BCC32's register ranking (quirk C25) | PlayerManager.cpp, processEvent, anchors (loadVehicle, push 0xe4) |
| `probe_all_cases.py U [REPLFILE]` | the whole processEvent plus one filler case of U uses; prints the register choice at six anchors | same |
| `multi_variants.py FILE VFILE` | like `scripts/variant_sim.py` but each variant is several `OLD ==> NEW` replacements (`\n` escaped); prints size, raw and `-S` similarity per variant | the function (processEvent address/size/symbol) at the top |
| `flag_probe.py SRC SYM:ADDR:SIZE,...` | compiles a recon file with 17 optimizer-flag variants (`-O-e`, `-O-v`, `-r-`, `-rd`, `-Os`, `-O1`, ...) and prints size/raw/-S per target function | none (general) |
| `ra_tests/` | generated test functions for quirk C25/C26 and the BitSet16 frame question: `t4`-`t12` (register ranking: use counts, loops, `if`s, inline branches), `b1`-`b3` (BitSet16 locals, inline locals, stale-state); `cc.sh NAME` compiles one and disassembles `f`; `rd.py DIS USES` reads which variables got a register | paths relative to `work/ra` (copy the folder there to run) |

Results they produced: `docs/BORLAND_QUIRKS.md` C25/C26, `docs/PROGRESS_LOG.md` "thirteenth session" (1), (3) and the
flag probe in `docs/TOOLCHAIN.md` (last section).

Shelved idea (owner, 2026-11-19: note it and keep it until someone picks it up): fold `multi_variants.py` into
`scripts/variant_sim.py` (several replacements per variant, any function by address) and read/write Latin-1 sources there.

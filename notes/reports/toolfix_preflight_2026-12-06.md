# swap_preflight_next.py (191st, 2026-12-06)

Gate: `python3 -I scripts/probes/preflight_next_gate.py a b c d` (set SS_PF_OUT=work/t191/preflight/gate/out; ~6 min). Result: GATE FAILED (1):
(a) all 5 met; (b) 91 lines (every 15th of 1363): 1 differs (false alarm: PlayerManager_pa.cpp 41b64c 6b83b7, old PASS, new FAIL), 0 fail in both;
(c) old gate G1-G4 same SCORE on old and new tool (G1 met, G2 MISS, G3 met, G4 MISS: G2/G4 were already stale against today's list); (d) median 2.78 s old, 2.76 s new.
Round 1 gave 5 false alarms; round 2 (the one allowed fix) left 1.

Env note: the preflight reads work/m4 for the other objects, so SS_WORK cannot point at an empty scratch folder; the new env SS_PF_OUT moves the tool's own objects (default work/preflight).

F1 (done, gated). Cause: scripts/swap_preflight.py demangle() printed the repeated argument `t1` as `arg1`, and the map spells `compareNames(const void*,const void*)` with no spaces, so the BOUND ELSEWHERE lookup (nameat) never matched. Change: demangle t<n> = n-th argument; nameat lookup via nospace(). Reason now: "bound elsewhere ... retail 0x530f68 but the relink binds the name to 0x4aedb4 (recon/program/code/fearPlugin_p1.cpp)". Case: gate (a) F1.
F2 (done, gated, one false alarm left). New step 2c: a relocation of the retail image whose target lies in [D0,D1) of the placed data on a byte the object does not hold as retail has it (compiler padding in the last dword) AND no relocation keeps the delinked block after D1 (up to the next swapped data) alive AND code exists between this part and the next swapped part. FAIL prints "give DATAEND=6e29e0 (the placement pass accepts it)" (verified by a second placement pass, +1.5 s on a FAIL only). Round 1 (any reference in the gap) gave 5 false alarms; added "borrowed byte" test, "swapped neighbour owns it", "block after is referenced", "no delinked code after". Left: PlayerManager_pa (gap [0x6b8472,0x6b8474), block [0x6b8474,0x6b8480) has no relocation, delinked code lies between it and pb, relink passes; anc_6b8474 is in x.map, so something I did not find keeps it).
F3 (done, gated). New step 2b: delink_retail.py's order test (sorted by text address, data/bss start below the dword-rounded end of an earlier part) against every other active line; reason names snowfall_p2b.cpp.
F4 (done, tested by monkeypatch only: dbg script lost with scratch; no real new line exists today). owners(): lines newer than prep.log with an object in work/m4 get their ranges from ONE placement pass on copies of the objects (written under the tool's out folder, work/m4 untouched). Without object: start address only, as before.

Still left out: publics of lines newer than the last map (F1 reads the map only); 2c sees relocations only; own-data end uses the object's bytes against retail's; the 2c keep-chain rule is a model of the delinker (derived from PlayerManager_pa, hostDelegate_x1f and four passing lines), not read from ILINK32.
Findings: none contradicting a table. docs/WORK_PACKAGES.md line "(175th)" about preflight not seeing two new MIDDW parts is addressed by F4 only where the object exists in work/m4.
Friction: the old gate's G2/G4 are stale (merged parts) and should be re-cut; the lead swaps the copy in (cp scripts/swap_preflight_next.py scripts/swap_preflight.py), the gate script imports both by path.

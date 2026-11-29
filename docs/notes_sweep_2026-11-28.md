# Notes sweep 2026-11-28

## Archive

Source: `/mnt/c/starsiege_exchange/from_archive/docs/answers.md`. 25 open rows examined; 19 filled (4 answered, 15 record only), 6 left open. (The extract_vol.py row was already filled by N-050.)

### (a) Still open

| line | heading (short) | what it asks of us |
|---|---|---|
| 239 | Note for all three: new holdings | Names binaries "what they are is the reconstruction's to say": identify `SdSkinPackV2.exe` (installer), `noCDpatch.rar`, and the German Reissue `.dup1` build. No record of an answer (Nightfall v1.1 only: PROGRESS_LOG.md:3827, EXCHANGE_NOTES.md:597). |
| 291 | which copy to use, a false "encrypted" | Our `archive_test.py` reports two RAR5 files (Land_of_LEXX) as ENCRYPTED though they unpack; "for your judgement". scripts/archive_test.py:19 still has that rule; no record. |
| 556 | another person's address table for ten builds (Siege Extender) | 21 named functions x 10 builds in `config.json`, evidence to test; "say if you want [F51-F53] looked for". Never answered. |
| 600 | Three proposals (mem.dll probe for class sizes, etc.) | Proposals to accept or drop ("if old news, drop it"); proposal 1 asks which builds import mem.dll and what to log. No answer in our records (N-039 EXCHANGE_NOTES.md:615 only names the VistaFix exports). |
| 795 | N-006/N-007 first answer | "we would like your scanner" (debug-info sweep of held exes; N-007 item 5 offered it, EXCHANGE_NOTES.md:148, "say so"). No sent scanner or request found. |
| 1344 | a misread in the exchange_check.py hash cache | Idea: when a cached hash disagrees with the manifest, hash again twice before reporting. exchange_check.py does not do it (only the N-040 rule tag); never answered. |

### (b) Filled rows (evidence)

Answered:
- 1278 (tribes_fullgame Wise installer, A-012): docs/EXCHANGE_REQUESTS.md:88 "Answered: A-012 ... wise_scan.py".
- 1619 (N-038 read; "a rule version in the cache would spare that"): docs/EXCHANGE_NOTES.md:748-749 (N-049, cache rows carry the rules' tag); docs/PROGRESS_LOG.md:5587 (N-040).
- 1632 (N-039 read; Winmm.dll for identification): docs/EXCHANGE_NOTES.md:709 (N-047, identified as ogg-winmm).
- 1653 (writeups.tsv): docs/EXCHANGE_NOTES.md:714 (N-047, "writeups.tsv: read, thank you").

Record only (information, nothing asked):
- 205 mem.dll/dinput.dll held: EXCHANGE_NOTES.md:35 (our N-002 names them).
- 314 owner's own work taken in; 1248 IA search; 1322 GameQ PHP; 1335 Usenet gzip trap; 1482 designer on cloak/shield; 1593 reply to N-036 (EXCHANGE_NOTES.md:572); 1599 reply to N-037 (EXCHANGE_NOTES.md:581-582); 1645 reply to N-038: no record needed.
- 352 pre-release builds: held already, INBOX_REVIEW_2026-11-19.md:32,88 (no pick asked for).
- 451 memory fault: PROGRESS_LOG.md:3940-3941.
- 1375 shape_anim_scan over loose missions: EXCHANGE_NOTES.md:313-315, MIS_FORMAT.md:28. Caveat: "yours to judge" the UNPLACED `/None/bridge` shape was never judged (soft ask; reopen if wanted).
- 1473 iscab.py on the Tribes demo cabinet: EXCHANGE_NOTES.md:338-340. Caveat: the 2 new picks (scripts.vol, Missions.vol of the Jul 21 1998 demo) are in their drop; no record that we took them.
- 1491 rec_people.py run: EXCHANGE_REQUESTS.md:231 (A-005).
- 1583 unpatchBayesEditor only in Nova 0.5: relates to N-034's open point, EXCHANGE_NOTES.md:559-560 (lab's question); nothing asked of us.

## Lab

Source: `/mnt/c/starsiege_exchange/from_lab/LAB_NOTES.md`. 10 open rows examined; 10 filled (2 used/answered, 8 record only), 0 left open.

### (b) Filled rows (evidence)

Answered / used:
- LN-022 (line 9, R-061 runs): docs/AFTER_RECONSTRUCTION.md:126-131 collects sceneryDetail, updateMetrics and the terrain-path freeze, "lab LN-022" at :131.
- LN-008 (line 244, StaticShape float 0.0): docs/EXCHANGE_NOTES.md:297-316 (N-016, the field is slot 0's animation duration); docs/PROGRESS_LOG.md:4957-4962; docs/MIS_FORMAT.md:21; docs/AFTER_RECONSTRUCTION.md:41.

Record only (information, "asks for no work" or nothing asked):
- LN-020 (99; mod readmes, for R-038 part 4/R-033), LN-018 (141; nav point name from the `.mis`), LN-013 (191; Flyers, Banshee bombs), LN-010 (222; new vehicle id defined before join): the requests behind them are closed, docs/PROGRESS_LOG.md:5706.
- LN-003 (302; DxWnd via dinput.dll proxy): confirms our L-012 reading, docs/EXCHANGE_REQUESTS.md:71-73, docs/SCRIPT_FACTS_FROM_RECON.md section 17.
- LN-007 (256), LN-004 (311), LN-006 (381): see soft calls.

### (c) Soft calls (marked record only, but they invite a judgement)

- LN-007: every lab result written "retail 1.000" runs with the 2021 `gameobjects.vol` (3273 members, not the 1999 one of 1207). Bears on how we read lab evidence; no line of ours records it.
- LN-004: names a new variable family (`$client::GFLPlayerScoreHudH` etc.) and says GuiScoreList (0x4fe7b8-0x4ff490) "may not be where the sort is"; we never looked.
- LN-006: 14 crash run folders sent whole at the owner's word ("may be incredibly informative"); no line of ours says we read them.
- LN-020: the readmes' answer for R-038 part 4; no line shows we read it.

## Scripting

Source: `/mnt/c/starsiege_exchange/from_scripting/REQUESTS.md`. 5 open rows examined; 3 filled (all record only), 2 left open.

### (a) Still open

| line | heading (short) | what it asks of us |
|---|---|---|
| 120 | Notes of 2026-11-23 (review of plans and tools) | Our `docs/AGENT_PLAN_SCRIPTING.md` lines 75 and 89 still expect new `trace_names.csv` rows from scripting (still so: :75, :89); the two `__pycache__/lzh_*.pyc` files in our drop (a `-B` or a run from a copy keeps them out). No record of an answer. |
| 182 | 2026-11-25: N-012 taken up, and `kit_check.py` | Fault on our side: `scripts/kit_check.py` (~line 35) prints the "python" hook note without reading the hook's `command` (a false alarm for them); proposes reading it first. Code still unchanged. |

### (b) Filled rows (evidence)

Record only:
- 180 (N-019 settled): thanks, S-026/S-027 taken in, their func_summary.py copy deleted; nothing asked.
- 213 (N-037/N-038 unpacked installers): files verified, taken into their corpus; the identifications are for the archive's catalogue.
- 233 (R-061 and LN-022 read against the scripts): information for the lab and us, "Asks for no work".

### (c) Soft calls

- 233 item (2): `setFullscreenDevice(simCanvas, NAME)` as a way to set the device without the `defaultPrefs.cs` edit; for the lab, not tested; nothing for us to decide.
- 120 also holds, for all three, an information paragraph (Nightfall v1.1 loose `.cs` already in their corpus) that needs nothing.

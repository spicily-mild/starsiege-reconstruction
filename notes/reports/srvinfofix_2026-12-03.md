# srvinfofix 2026-12-03 (guiServerInfo)
- showMissionName 0x4faef0: port_file's "DIFF length 70 vs 316" is an artefact (retail size includes the helper block that follows); earlier report: EXACT (52 B).
- compareServerRows 0x4fb02c: still DIFF 97.7% (try_func.py), 493 vs 495 B. Column-0 idiom `movsx ebx,al/cmp ebx,1/sbb ebx,ebx/neg ebx` vs bcc `test al,al/sete bl/and ebx,1`.
  This run (10 more spellings, work/srvinfofix): !(a->ready+0), ==0 with +0, !(int), !+, *1, |0 (all unchanged); (unsigned)ready<1u (movsx edx,cmp,setb, 497 B, 97.4%); ~x==-1; ?: ; -x==0; `int less` (worse: 2 more diffs). None moves the first difference. Stop rule.
- Nothing written to recon/. No part, no swaps line.
```records
log
  session: srvinfofix 2026-12-03
  text: guiServerInfo compareServerRows stays DIFF 97.7% (try_func.py); 10 more column-0 spellings, none moves the sbb/neg idiom; showMissionName port_file DIFF is a size artefact (EXACT per srvinfo 2026-11-23)
```

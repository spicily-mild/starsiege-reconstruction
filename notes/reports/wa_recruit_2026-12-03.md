# wa_recruit 2026-12-03 (RecruitDelegate + HostDelegate family, 0x530dc0-0x535400)
- NEW PART recon/program/code/recruitDelegate_x1.cpp: RecruitDelegate::onMessage 0x530dc0 (slot 32, 172 B), EXACT (port_file.py 100%), preflight PASS with _DATA=6e2220 (default _DATA 6e2211 fails O3, mid-dword).
  swaps line: recon/program/code/recruitDelegate_x1.cpp 530dc0 6e2220
- RecruitDelegate::fillPilotList 0x530c4c: 94.7% (port_file.py), registers only (this/list esi<->edi): functional (try_func -S 100%). 5 spellings (condition, decl order, braces, temp) did not move it. Blocks the whole recruitDelegate.cpp swap.
- HostDelegate::isNumber 0x534dc8 (47 B): 29.8% (port_file.py) draft; best spelling 78.7% (try_func): `len=strlen; i=0; p=text; while(i<len){if(!isspace(*p))return false; i++; p++;}` ; still differs in register assignment (i/p swapped, extra mov) . 3 rounds, stop rule. Draft in hostDelegate.cpp not changed.
- Not worked: the other unstarted holes (0x530f68 7368 B, 0x532d54 8356 B drafts at 3-50%), Vector tail 0x535314.
- Lab proposals: none
```records
class_run:
  file: recruitDelegate.cpp
  retail_range: 0x530b24-0x530fcc
  runs: 1
  written: 1
  exact_swapped: 0
  exact_waiting: 1
  functional: 1
  diff: 0
  left: 0
  report: recon/notes/reports/wa_recruit_2026-12-03.md
```

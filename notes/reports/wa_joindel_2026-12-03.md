# wa_joindel 2026-12-03 (SimGui::JoinDelegate 0x535478-0x537ea8)
Worked: AddressBook::readQuoted 0x535478 (guess 0.3). Draft joinDelegate.cpp 24.4% (port_file.py); best spelling now 97.3% (try_func.py strict), -S 99.1%.
Winning change: first loop `for(;;){ if (stream->read(1,&c)) { if (c=='"') break; } else return false; }`; then `int limit = size-1; int i=0; char *p=buf; while(i<limit){...}`.
Remaining: retail copies buf through eax (`mov eax,[ebp-8]; mov esi,eax`), ours loads esi directly (2 bytes shorter). Variants tried: p=&buf[0], &buf[i], buf+i, split decl: no change; permuter (1 run): no better. Stop rule reached.
Not worked: other 26 open functions (draft joinDelegate.cpp has 23 EXACT/CALLS drafts not swapped; showList 21%, onGameInfo 5%, pollMaster 96.8%, checkSelected 86.2%, setupAddDialog 67.7% by port_file.py).
Variant files: recon/program/tools_wa_joindel/ (best = wa_joindel_b1.txt).
```records
log
  session: wa_joindel 2026-12-03
  text: readQuoted 0x535478 reaches 97.3% (try_func strict): first loop if/else-return-false form; remaining one extra mov eax,buf hop; stop rule
```

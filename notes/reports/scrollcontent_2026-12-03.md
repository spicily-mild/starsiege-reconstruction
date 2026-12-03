# scrollcontent (ScrollContentCtrl/ScrollCtrl 0x5c8c68-0x5c9e00) 2026-12-03

Open: 0x5c8c68 ctor (176 B, ScrollContentCtrl; emits vtable/thunks, C30: waits for the whole class, not worked beyond that; blocker is read 0x5cabec per b_scrollctrl) and 0x5c9d98 ScrollCtrl::scrollTo (196 B).

| addr | function | verdict |
|---|---|---|
| 0x5c9d98 | ScrollCtrl::scrollTo(Int32,Int32) | DIFF 75.7% (try_func.py strict); 100% (try_func -S, registers ignored) = functional candidate. Retail: x=esi, y=edi, ctrl=ebp; ours x=edi, y=ebp, ctrl=esi. Variants: ternary max/min form (73.1%), setUpdate before ext (66.7%), split declarations (60.0%); permuter (3 rounds, 72 candidates): none exact. Stop rule. Draft = existing text in recon/simgui/code/simGuiScrollCtrl.cpp:544 (unchanged); work in work/scrollcontent/ |
| 0x5c8c68 | ScrollContentCtrl ctor | not worked (C30, whole-class blocker) |

Lab proposals: none

```records
log:
  session: 149th scrollcontent
  text: ScrollCtrl::scrollTo 0x5c9d98 stays 75.7% (port_file/try_func strict), -S 100% register-only; 3 spellings + permuter (72 candidates) no exact; stop rule
```

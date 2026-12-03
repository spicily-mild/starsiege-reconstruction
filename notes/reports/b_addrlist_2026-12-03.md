# b_addrlist 2026-12-03: GuiAddrList::onRender 0x4e3c58 (blocker 164 B, simGuiAddrList.cpp)
Result: no match, stop rule. try_func.py strict 76.5% (805 B vs 846 B, 269 vs 275 insns).
Tried (2 rounds, work/b_addrlist/): (1) -O-c for the function (no change; pragma option is not allowed in recon anyway);
(2) hBmpRow tested through a Resource<GFXBitmap>* local (identical output). Not moved: first difference is frame -0x3c vs -0x44
(retail has more spill slots, no edi register variable), retail reloads cellHeight [ebx+0x2fc] and textList.size() [ebx+0x2e0] at
each use (idiv dword ptr [ebx+0x2fc]), and the Resource test is `mov ecx,[eax]; mov eax,[ecx+0x14]` through an address.
Same class of problem as GuiTextList::onRender 0x4e3044: both are probably one root cause (member loads not CSE'd, fewer register variables).

```records
log:
  session: b_addrlist 2026-12-03
  text: GuiAddrList::onRender 0x4e3c58 stays DIFF 76.5% (try_func.py strict); 2 more rounds (-O-c no change; Resource via pointer local no change); retail reloads this->cellHeight/textList.size() per use and has a bigger frame (-0x44, no edi register variable)
```

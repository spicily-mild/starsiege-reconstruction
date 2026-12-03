# b_scrollctrl (0x5c8c68 simGuiScrollCtrl ctor group) 2026-12-03
Result: not unblocked. Blocker = whole class (ctor emits vtable 0x6f9644 + thunks) needs read 0x5cabec, scrollTo 0x5c9d98, contentChild 0x5c8b34 exact; all three still DIFF.
read 0x5cabec: retail keeps a real bool local at ebp-0xa (dead store of tmp!=0, temp char at ebp-0xb); bcc puts temp at ebp-0xa, drops the store (89.1%, try_func.py). Round 1 (this run): init `= false`, second bool copy (87.6%), declaration first (89.1%). Round 2: `unusedFlag = unusedFlag;` (87.6%), Bool* cast (78.6%). First difference unmoved. Stop rule.
scrollTo / contentChild: not retried (see tools_scrollctrl/NOTES.txt: register order only; no accessible spelling).
```records
log:
  session: 149th b_scrollctrl
  text: ScrollCtrl::read dead-bool store: 5 more spellings (init, copy, decl order, self-assign, Bool* cast) none moves the first difference; 0x5c8c68 blocker unchanged
```

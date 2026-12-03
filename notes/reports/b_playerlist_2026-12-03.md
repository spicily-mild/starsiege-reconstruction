# b_playerlist 2026-12-03: comparePlayers 0x4e43a4 (simGuiPlayerList.cpp)
Result: DIFF, not exact; stop rule reached (2 rounds, 8 spellings of the team case).
New finding: `if (a->team != b->team) { less = a->team < b->team; } else tie = true;` makes the b->team reload (`mov cl,[edi+0x17]`) appear and size 348 B = retail (97.7% funcdiff -s). The only remaining difference is branch layout: ours `je tie-block` with the tie block after the else code (`jmp` over it), retail `jne else` with the tie block inline right after the compare (mov byte [ebp-1],1 / jmp end). Original `==` spellings give 345 B (reuse of dl). Not moved: `!(a!=b)`, temp char, less-first.
Not integrated (97.7% < 98.0% by the tool, though size matches).
```records
log
  session: b_playerlist 2026-12-03
  text: comparePlayers team case: `if (a->team != b->team) less = a->team < b->team; else tie = true;` gives the b->team reload and 348 B; remaining difference only branch layout (je to tie block vs inline jne); 8 spellings, stop rule
```

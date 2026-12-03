# shieldsfix 2026-12-03 (simGuiHudShields, tickHighlight 0x519fc0 and drawLabels 0x51a884)
No exact function; nothing to swap. Work copy: work/shieldsfix/simGuiHudShields.cpp (unchanged original).
Baseline (port_file.py): tickHighlight 12.7% (+ -S 79.1%), drawLabels 18.3% (-S 98.3%, strict 81.6%).
tickHighlight rounds (try_func.py): compare operand order, `if(*s)`, ternary (59.1%), `c=*s` local (-S 88.8%, strict 51.3%, 92 insns like retail but
spills differ), `*s!=hp`, store-then-override, dst variable removed (-S 88.8% / 87.7%). First difference unmoved: retail keeps src/y/x in esi/edi/ebx,
d in [esp+8], compares with the global through memory; ours takes ebp and loads the global into a register. Register allocation: functional-class (C117-like), stop rule.
drawLabels rounds: `Point2I p=lineA; p+=off` (-S 89.5%), `p=lineA;q=lineB;p+=off;q+=off` (-S 93.9%, strict 91.6%); original member-wise form stays best (-S 98.3%).
Retail forms `lea edx,&p` early and reloads off.y from the stack late; not reproduced.
## Lab proposals
none
```records
log
  session: shieldsfix 2026-12-03
  text: simGuiHudShields tickHighlight (-S 88.8% best, strict 51.3%) and drawLabels (-S 98.3%) re-tried 2 rounds each, no move; stop rule
```

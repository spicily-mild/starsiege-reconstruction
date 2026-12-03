# b_hudradar, HudMtrRadar ctor 0x5148cc (2 rounds)
Round 1: locals/parenthesising of the two sqrt operands: no change (90.7% -S). Round 2: `int a=A; int h=B>>1; int r=a*a-h*h; X=(float)m_sqrt_(r);` for both sqrt lines (and the 2 in radarConsts[1]):
funcdiff -S 90.7% -> 94.1% (try_func.py -S; strict 78.0 -> 80.0). The imul esi,edi / one-operand imul shape now matches retail; the sqrt operand a is loaded first as in retail.
Remaining: register choice only (ours eax/edx for a and h, retail edi/ebp) plus one hoisted `xor ecx,ecx` position: C117 / register-only = functional-class. No exact result, no .new.cpp.
Variant saved: recon/program/tools_b_hudradar/ctor_variant.txt (whole file with the variant). Not a swap.
```records
blocker
  blocker_addr: 0x5148cc
  rounds: 2
  what_differs_now: sqrt operands now 94.1% funcdiff -S (was 88%); only register choice (a,h in eax/edx vs edi/ebp) and xor ecx hoist left; 15 other DIFF unchanged
```

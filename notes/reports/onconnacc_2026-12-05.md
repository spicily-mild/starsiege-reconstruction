# onConnectionAccepted (ESCSDelegate, retail 0x45d5c8) - run onconnacc, 2026-12-05

Result: strict 59.4% (port-style `scripts/try_func.py recon/program/code/esCSDelegate.cpp onConnectionAccepted 0x45d5c8`, line `DIFF 59.4%`), from 53.5%. Not exact: stop rule reached. 79.x% under -s (structural, from funcdiff) for the last state is higher; strict figure is the one to record.

First difference before: frame `add esp,-0xfc` vs retail `-0x138`; then the BitStream inline ctor parameters in ebx/edi (retail: [ebp-0xc],[ebp-0x10]).
After: same first line (frame 0x12c vs 0x138; data/size params still in ebx/eax). Everything after the loops' list access now matches.

Tried (one line each)
- ps and i declared at function top (also `ps = NULL`): no change.
- Lists reached through `VectorPtr<T> *vlist/clist/wlist = &Defs` as in sendConnectInfo: 53.5 -> 56.0% (the loops now take the global's address in esi like retail).
- positiveOr spellings (A..Q, about 13): the inline temp/param copy only appears when the body has a local (`int r = ...; return r;`), 59.1%; template, const, static, struct member, if/else forms: no gain.
- Readers as inline helpers `readInt32/readFloat32(BitStream*)` + `positiveLimit(int)` for the float limits: float path now converts once like retail (one ftol), 56.8 -> 59.4% with `int r = x; return r;` in readInt32.
- Top-of-function k/count/def declarations: 54.4% (worse); reverted.
- cpp_permuter: ran 15 min with no result (function too large).

Cause that is left: retail keeps every inline temp and by-value param on the stack (all three registers are held by vc/ps/loop variables across the early part), ours register-allocates them (ebx/esi). Not found which source form blocks that. The bool/BYTE/Point2F setters (retail's param copies [ebp-0x5e].. [ebp-0x78]) are not written.

Header requests: none. UNRESOLVED callee names: none seen (all callees keep their real names; the draft file was edited only in the function, plus inline helpers readInt32/readFloat32/positiveLimit, guessed names 0.2).
Files: recon/program/code/esCSDelegate.cpp (function only + 3 inline helpers before it; positiveOr unchanged). Work: work/onconnacc/.

```records
log:
  session: onconnacc 2026-12-05
  text: ESCSDelegate::onConnectionAccepted strict 53.5% -> 59.4%; stop rule; retail keeps inline temps/params on the stack, ours uses ebx/esi; list-pointer form (VectorPtr*) matched the loops
```

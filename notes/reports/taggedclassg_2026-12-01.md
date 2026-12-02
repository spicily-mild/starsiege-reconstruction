# taggedclassg run 2026-12-01 (Persistent::TaggedClass<GameStatusEvent>, retail 0x425450-0x425ba4)

Result: no part written. The range is the tail of the PlayerManager file, not a class file of its own.

Evidence
- Vtable 0x6b8b14: create 0x4253dc (new GameStatusEvent: size 32, vtable 0x6b8e38, type 0x45d, flags |= 1|8), dump 0x425434 ("%8d %s\n", 0x6b8937),
  initFields 0x425450 (8 B, call 0x564f74 Persistent::Base::initPersistFields). Only 0x425450 lies in my limits; 0x4253dc/0x425434 are before them.
- 0x425458-0x42591c is data in the code segment (type descriptors; 0x4254e0 is a 4 B `xor eax,eax; ret` virtual), 0x42591c a further descriptor block (end hint:
  Vector<PlayerRep *>, ScoreRowInfo[4]: PlayerManager's own types), 0x425a84 starts ~SimObject (another file).
- Test compile (recon/program/code/taggedClassGameStatusEvent.cpp, static t of GameStatusEvent): the object holds only the static initialiser and getClass, no communal
  members (create/dump/initFields appear only when the whole file is linked, as in cdAudio.cpp's tail). Nothing at 0x425450 can be a part alone.

Functions: 0x425450 initFields (guess name from template, 0.9): written as the template's own member, not separately matchable (communal). 0x425458, 0x4254e0 (apart from the 4 B function), 0x42591c: data, not code.

Counts: written 0 parts / exact 0 / functional 0 / diff 0 / unwritten 1 (the 8 B communal).
Blocker: the communal tail of PlayerManager (0x4253dc-0x425458) swaps only with the whole PlayerManager file (PlayerManager_wip parked, E1b).
Requests: none. New function starts: 0x4254e0 (4 B, xor eax,eax) is a separate tiny virtual before the descriptors.

Lab proposals: none

```records
not_run:
  range: 0x425450-0x425ba4
  name: Persistent::TaggedClass<GameStatusEvent>
  why: communal members and type descriptors at the tail of the PlayerManager file; no file of its own
```

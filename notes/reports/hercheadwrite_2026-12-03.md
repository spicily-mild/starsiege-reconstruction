# hercheadwrite 2026-12-03
Deadline 10 min after start: nothing written. 7 functions NOT WORKED (reset, processEvent, onSimActionEvent, onSimRenderQueryImage,
dtor, static dtor, inline virtuals). herc_p1.new2.cpp = herc_p1.new.cpp plus a decoded draft comment of reset 0x49ab04
(Tank::reset is the twin). Blocker for reset: herc_p.h pads at +0xcd0/+0xcdc/+0xce0/+0xcec/+0xd18/+0xc30 need named members.
Lab proposals: none
```records
header_request
  header: herc_p.h
  change: name members at +0xcd0,+0xcdc,+0xce0 (floats), +0xcec (0x30 B block), +0xd18 (int, reset sets -1), +0xc30 (byte)
  evidence: Herc::reset 0x49ab04 writes them (retdis)
```

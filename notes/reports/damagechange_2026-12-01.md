# damagechange (DamageChangedEvent), 2026-12-01: NOT A CLASS RUN, nothing written

Bounds: 0x4474e8-0x4477f8 holds no authored function. It is the compiler-emitted communal tail of the Turret file (Turret end block: TaggedClass<Turret> 0x4474cc, initPersistFields forwarder 0x4474e8; then type descriptors and implicit deleting dtors of classes the Turret code instantiates inline), continuing to 0x447e04.
- 0x4474e8 initPersistFields forwarder (end block of Turret, 8 B)
- 0x4474f0-0x447548 type descriptor IssueOrderEvent (88 B), 0x447548 its implicit dtor (28 B)
- 0x447564-0x4475c0 type descriptor DamageChangedEvent (92 B, size 0x24, base SimEvent), 0x4475c0 implicit dtor (28 B, slot 9 of vtable 0x6b9a74; no vptr store, no base dtor call)
- 0x4475dc dtor (calls ~AbstractTaggedClass), 0x447604 dtor of a member at +0x40 (calls 0x402528), data blocks, 0x4477d0 ~SimCollisionImage deleting dtor.
Evidence: xref of vtable 0x6b9a74: only Turret function 0x445480 (setTarget, 352 B, unstarted) and Vehicle::setTarget 0x46f30c build the event inline (ctor inline).
Probe (recon/program/tools_damagechange/probe_ctor_only.txt): a file with only the class and an out-of-line ctor emits COMDATs tpdsc 0x5c B and implicit dtor 0x1c B, exactly the retail sizes; an explicit ~DamageChangedEvent(){} gives 23 B (C84). The bytes appear only as a by-product of a function that constructs the event: Turret::setTarget 0x445480 (outside my limits). No partial file possible: the ctor would be 52 B of extra code.
Layout: 36 B = SimEvent 0x20 + one int at +0x20 (name GUESS 0.2 "damage"); event type 0x451.
Leftover: recon/include/damageChangedEvent_p.h (created before the finding; the guard hook blocked its removal during a check): unused, delete it.

Lab proposals: none.
Request: write Turret::setTarget 0x445480 in the Turret file; the communal tail 0x4474f0-0x447e04 follows from it.

```records
not_run
  range: 0x4474e8-0x4477f8
  name: DamageChangedEvent
  why: communal tail of the Turret file (type descriptors and implicit dtors), no authored function; reproducible only inside Turret::setTarget 0x445480
```

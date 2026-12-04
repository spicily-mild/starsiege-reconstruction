# csdelegate2 (retail 0x66ddc4-0x66deec), 2026-12-04

Result: no file written. The rows are the communal/inline tail of the already swapped netCSDelegate_p1/p2 (1999 file netCSDelegate.cpp), not a class run.

Evidence
- 0x66ddc4 ret = CSDelegate::kick (vtable slot 37; defined inline in recon/include/netCSDelegate.h). 0x66ddc8/d0/d8 = three `add eax,-0x4c; jmp` thunks
  (DNet::Session secondary-base entries onConnection/onNotify/onReceive). 0x66dde0 = Vector<Net::Addr>::~Vector (called from 0x66db22),
  0x66de10 = Vector<Addr>::Vector(short) (sets block size, flags 0, array 0), 0x66de2c = Vector<Addr>::resize (sizeof Addr 256: shl 8; called from processLists 0x66ca3c),
  0x66dec4 = Persistent::TaggedClass<Net::CSDelegate>::~TaggedClass (its address is the dtor slot in the type-info block 0x66dd0c-0x66ddbc, which holds the name "Persistent::TaggedClass<Net::CSDelegate>").
- Compiling netCSDelegate_p1.cpp / _p2.cpp already emits all of these: p1.obj holds `@Net@CSDelegate@3` (vtable), `@Net@CSDelegate@kick$qqripxc`;
  p2.obj's COMDEF list holds the full `Vector$t8Net@Addr` set (dtor, ctor, resize, ...), TaggedClass<CSDelegate>::~ and the typeinfo block.
  Nothing is left to write: the functions are template instances and inline virtuals of the existing parts. A separate csDelegate2.cpp would only duplicate them
  (an empty-code TU compiles to `_TEXT -`).
- 0x66db34-0x66ddc4 (Vector<PingEntry>/<GameEntry> triples, typeinfo, TaggedClass create/dump/initFields) is the same tail, outside my limits.
- p2's swapped range ends at 0x66db34; the tail from there to 0x66deec is retail-delinked, so the rows stay "open" in the status table without any missing source.

Counts: written 0.

Lab proposals: none.

```records
not_run:
  range: 0x66ddc4-0x66deec
  name: communal/inline tail of netCSDelegate (kick, 3 Session thunks, Vector<Net::Addr> dtor/ctor/resize, TaggedClass<Net::CSDelegate> dtor)
  why: all emitted by the existing netCSDelegate_p1/p2 compiles (p1.obj has the vtable and kick, p2.obj the Vector<Addr> set); needs a delinker chain rule or a communal-only tail part from 0x66db34, not new source
```

# weaparray 2026-12-03 (WeaponArrayMountEvent leftovers, 0x49a6b8-0x49a7b4)
No code written. The "4 open functions" are not matchable functions of a class:
- 0x49a6b8 (104 B): compiler static-init of file globals: Random(0x8377) at 0x7204c4 (call 0x645878), Vector ctor at 0x7208c0 (0x402558, blocksize 5), TaggedClass<WeaponArrayMountEvent> t at 0x6c7860 (AbstractTaggedClass ctor, vtable 0x6c7924, tag 'WAME', 0x44a, linkTag, convertClassName).
- 0x49a720 (28 B): its exit function (~AbstractTaggedClass 0x564cd0, vector dtor 0x402528). Both are generated from file-scope globals; they only come with the whole file's data, which must follow code order (0x6c7860..0x6c7930 statics, 0x7204c4, 0x7208c0). Same reason as weapbtail 2026-11-30 "Not worked".
- 0x49a73c-0x49a7b3 (120 B): data in text (TaggedClass<WeaponArrayMountEvent> RTTI descriptor and the string "Persistent::TaggedClass<WeaponArrayMountEvent>"-like text, visible in the disassembly), a template instance, communal.
- 0x49a7b4 TaggedClass create function belongs to the same template instance group.
Verdict: communal/file-owned; needs the owning Weapon file B whole-file part (static data + descriptors to 0x49a95c). Nothing swappable alone.
## Lab proposals
none
```records
not_run:
  range: 0x49a6b8-0x49a7b4
  name: WeaponArrayMountEvent static init/exit, TaggedClass instance data
  why: compiler-generated from file-scope globals (Random, Vector, TaggedClass t) and template-instance data in text; only matches with the owning file's whole data layout
```

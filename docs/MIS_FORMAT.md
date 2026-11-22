# The `.mis` mission file: container layout (retail 1.000)

Written 2026-11-22 for the lab's request L-007 (part 1, the container). Tool: `scripts/mis_tool.py` (`dump`, `build`, `check`;
standard library). Evidence: byte-exact retail code (Persistent::Base store/load, SimSet::read 0x5800a0, SimGroup::read 0x58064c,
the string reader beside it) and `check` over the 75 `.mis` files of the retail 1.000 install: 75 of 75 given back byte for byte,
7,852 objects, 24 classes (the same objects `scripts/parse_mission.py` finds).

- A `.mis` is one persistent object (in every retail file a SimGroup) and nothing after it.
- **Object:** header u32 (a FOURCC tag such as `SIMG`, `HERC`, `DPNT`, or for a class registered without a tag its numeric id,
  e.g. 256 StaticShape, 268 StaticInterior), u32 size of what follows, u32 version, the class's own data. An odd size is followed by
  one pad byte; **37 of the 75 retail files end without the last pad byte** (the tool keeps that as `"pad": null`).
- **Groups** (SimGroup, SimShapeGroup, SimCameraPathGroup, ESDropPointGroup): u32 child count, the children, then one name per
  child: u8 length and the bytes, 0 for no name. A child's name lives in its parent group, not in the child.
  A set (SimSet) would be the same without the names; none occurs in the retail missions.
- Header-to-class mapping: `tables/persist_classes_retail.csv` (tag or id, class, the retail read function of each class).
- **Not decoded yet (part 2, with each class's run):** the data of the 20 leaf classes. Herc, Tank and Flyer data is an LZH
  stream holding the Vehicle record (`lzh_decode.py`; the start of it: `decode_vehicle_config.py`); the stock mission vehicles
  carry one string in it, the skin bitmap name. **Which field is the pilot is not known yet**: the Vehicle record has an optional
  name and two other strings, all empty except the skin in the stock files.
- What can be done now: take objects out of a group (the name goes with the node), add a copy of an object from any retail
  mission (it keeps the position and fields of the object it was copied from), make N copies. Moving an object needs its class's
  fields (part 2); until then a script can move it after the load.

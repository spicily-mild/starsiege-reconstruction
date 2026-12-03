# vehcunpack report, 2026-12-03 (time-boxed, Vehicle::unpackUpdate 0x47fd5c)

No earlier draft existed (grep found only comments). Written from scratch: `recon/program/code/vehicle_unpackUpdate.draft.cpp`
(signature `unpackUpdate(Net::GhostManager *gm, BitStream *stream)`, as in vehicle_p.h). It covers the FIRST PART only (decompile lines 1-~330 of ~811):
initial branch (manager==0), update branch (setCloaked), shape-name block (setSkinPattern/loadSkin/useCurrentMats, strnew), flag 0x800, flag 0x40 read.
Not written: the controlled branch (0x495f6c, 0x40e5d0, ToggledSystem::setActive, 0x465704, 0x4646f0, mount bits), the else part (0x4843b0, 0x4965f8 chain,
0x54cf98), mode/damage-list part, readFloat +0x3a8, team bits, part index, six scaled ints.

Verdict: DIFF, 30.6% (try_func.py strict) of the whole 5,668 B function; the written prefix tracks retail closely up to the slot loop.
First differences: frame `add esp,-0x7c` vs retail -0x1c0 (missing remainder, expected); slot loop registers (retail edi=counter, ebp=pointer; ours swapped:
tried getSlotCopy() pointer form, worse 28.2%); `flag20d` goes through a stack temp [esp+0x11] in retail (bool local did not reproduce it).
Helper names used: findVehicleDefinition(id)->slotList.getCount (0x4670c0), WeaponGroup::setMember (0x496d88), ResHolder via manager->findObject(2).
Name guesses: none new (f40 local unnamed).

## Lab proposals
none

```records
log
  session: vehcunpack 2026-12-03
  text: Vehicle::unpackUpdate first part (initial/update branch, shape name, flags 0x800/0x40) drafted in vehicle_unpackUpdate.draft.cpp, 30.6% (try_func.py) of whole function; rest (decompile lines 330-811) not written
```

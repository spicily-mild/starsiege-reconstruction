# wa_vehorders2 (vehicleOrders 0x4ad060-0x4ad8a8)
- 0x4ad1e0 Vehicle::nextLiveMember: 100.0% (try_func.py), already known exact but dead (vehicleOrders_p5; ILINK32 drops unreferenced object), not swappable.
- 0x4ad060 Vehicle::aiUpdateManeuver: 91.2% (try_func.py), 100% -S; registers only (nav in edx, unk78 in ecx; needs chooseManeuver(Navigator*,int) header change, in swapped vehicle_p2k). Stop rule, nothing new.
- 0x4ad0c8 nearestGroupMember: functional already. 0x4ad80c-0x4ad8a8: type descriptors (data), not code.
- No swaps lines, no files written. Nothing else open outside the vehord2-4 functions.
```records
log
  session: wa_vehorders2
  text: vehicleOrders 0x4ad060-0x4ad8a8 re-checked: nextLiveMember 100% (dead object), aiUpdateManeuver 91.2% try_func (regs only); nothing new
```

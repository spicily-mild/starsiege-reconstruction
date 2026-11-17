# AI orders: how `order()` reaches a vehicle (reconstruction)

This is a reconstruction of behaviour and structure from the 1.004 exe. It is not original
source code. Addresses are virtual addresses in `Starsiege_1004.exe`. Confidence levels are
those recorded in `code_analysis_names.csv`.

## Path through the code

1. **Script command.** HercPlugin registers `order` (id 16) and `orderSquadMate` (id 17).
   Their cases in the HercPlugin dispatcher, at 0x4A9D98 and 0x4A9E6F, are identical except
   for a flag: 0 for `order`, 1 for `orderSquadMate`.
   - Each case looks up the first argument through the server manager.
   - If the object `dynamic_cast`s to `Turret`, it calls **0x4492D4 parseTurretOrder**.
   - Otherwise it calls **0x4AD848 parseOrder**(argc, argv, isSquadMate).
2. **Keyword lookup.** **0x4AD774** does a case-insensitive `stricmp` scan of a 17-entry
   `{name, id}` table at **0x6ECC9C** (table below). It returns -1 if nothing matches, and the
   console then prints `parseOrder: unknown order: %s`.
3. **Event.** For each order, parseOrder builds an **IssueOrderEvent** and posts it to the target
   object, or to every member when the target is a `SimSet`. It uses a SimSet iterator: begin
   0x5A3580, next 0x5A35C8, end 0x5A3690. Delivery is a call to the object's vtable slot 8
   (`processEvent`).
4. **Receivers.** `processEvent` case 0x464 goes to:
   - **0x4AF8C4 Vehicle::onIssueOrderEvent**, which switches on the order id and calls one
     `applyOrder*` function per order (listed below);
   - **0x4428F0 Flyer::onIssueOrderEvent**, which handles `Height` and `FlyThrough`;
   - **0x4494E0 Turret::onIssueOrderEvent**.
5. **Order objects.** Long-running orders are kept as small polymorphic objects. RTTI sizes:
   - `Vehicle::Order`: 12 bytes, base class;
   - `OrderAttack`: 28;
   - `OrderGuard`: 40;
   - `OrderRetreat`: 40;
   - `OrderFormation`: 24.

   They are stored in a `VectorPtr<Vehicle::Order*>`. The AI also builds `OrderAttack` and
   `OrderRetreat` objects itself, in 0x47728C, 0x47D798 and 0x47F68C.

## Order keyword table (0x6ECC9C)

| keyword | id | parseOrder argument | Vehicle handler |
|---|---|---|---|
| Clear | 0x1 | — | 0x4AFA8C |
| Attack | 0x2 | target object / `pick()` | 0x4AFAB8 (creates OrderAttack) |
| Guard | 0x4 | object, path, or 3 floats (`atof` ×3) | 0x4AFB24 (creates OrderGuard) |
| Formation | 0x8 | formation name (`newFormation`) | 0x4AFC2C (creates OrderFormation) |
| Speed | 0x10 | `low`=0, `medium`=1, `high`=2; **anything else = 0** | 0x4AFDF0 |
| Retreat | 0x20 | — | 0x4AFE10 (creates OrderRetreat) |
| **Rotation** | 0x40 | (no stock script uses it) | 0x4AFEAC (creates OrderFormation) |
| Height | 0x80 | two integers (min, max) | Flyer only |
| FlyThrough | 0x100 | boolean | Flyer only |
| ZigZag | 0x200 | boolean | 0x4B032C |
| **Acknowledge** | 0x400 | boolean (no stock script uses it) | 0x4B035C |
| MakeLeader | 0x4000000 | boolean | 0x4AFFD8 |
| HoldFire | 0x8000000 | boolean | 0x4B0110 |
| HoldPosition | 0x10000000 | boolean | 0x4B0194 |
| Cloak | 0x20000000 | boolean | 0x4B01C4 |
| UseActiveRadar | 0x40000000 | boolean | 0x4B020C |
| ShutDown | 0x80000000 | boolean | 0x4B026C |

The ids are bit flags. The low bits (≤ 0x400) are movement and targeting orders. The high
bits look like persistent state switches. All boolean orders share one parser block, 0x4AF55B.
That block treats only `true`, `on` and `set` as true (case-insensitive); **any other value is
false**.

## IssueOrderEvent (RTTI size 52, type 0x464)

| offset | meaning (from the parseOrder stores) |
|---|---|
| +0x00 | vtable 0x6DD184 |
| +0x04 | event type 0x464 |
| +0x08…+0x1F | SimEvent base fields |
| +0x20 | byte: from `orderSquadMate`; set to 0 by the Speed, Height and FlyThrough paths |
| +0x24 | order id (table above) |
| +0x28 | target or object argument; 0 for the boolean orders |
| +0x2C | first value (boolean, speed level, …) |
| +0x30 | second value (e.g. Height max); 0 for the boolean orders |

The handlers are now traced (see "Inside the handlers" below). The +0x2C/+0x30 split in this table was partly wrong: Speed uses +0x30.

## Consequences for the stock scripts

- `order(x, Speed, meduim)` in CE2 and `order(x, speed, slow)` in CE3 both silently fall back
  to `low`. CE2 meant `medium`, so its patrols move slower than designed.
- Formation names must match a `newFormation` from the same script, compared case-insensitively.
- `Rotation` and `Acknowledge` are working orders that no shipped script uses.

## Inside the handlers (decoded 2026-11-16 from the Ghidra export)

**Vehicle order state.**
- **+0x750, the order flag word.** It uses the same bits as the keyword ids. The boolean orders just set or clear their bit there, with the value taken from event **+0x2C**:
  - HoldFire 0x8000000;
  - HoldPosition 0x10000000;
  - Cloak 0x20000000, which also calls the cloak toggle 0x46B648;
  - UseActiveRadar 0x40000000, which also sets bit 0x800 at +0x5D4;
  - ShutDown 0x80000000, which also sets bit 0x10 at +0x5D4 and calls vfunc +0xE4;
  - ZigZag 0x200;
  - MakeLeader 0x4000000. This one first clears the bit on every other member of the vehicle's group and moves this vehicle to the head of the group.
- **+0x754 / +0x758 / +0x760, the order stack.** It is a VectorPtr<Order*>: count, capacity and data.
- **+0x740** is the speed level.
- **+0x744 / +0x748 / +0x74C** are the formation slot data.
- **+0x431** is a re-entrancy guard.

**Order objects.**
- **Layout.** `[0]` vtable, `[1]` vehicle, `[2]` order id, `[3]` target object id, `[4..]` order data (position or formation).
- **Slot 0, `accept`.** It pushes the order onto the vehicle's stack. For Attack and Retreat it first looks for an existing order of the same kind.
- **Slot 1, `activate`.** It points the vehicle's navigator (+0x2F4) at the target:
  - Attack looks the target up and uses the attack-distance table at 0x748EB8;
  - Guard uses an object or a point;
  - Formation uses a leader and a slot;
  - Retreat uses an object or a point.

| addr | proposed name | behaviour |
|---|---|---|
| 0x4B037C | Vehicle::pushOrder(order) | with the +0x431 guard: calls `order->accept()`, then `order->activate(0)` if accepted |
| 0x4B03B4 | Vehicle::popOrder | deletes the top order and activates the next one down |
| 0x4AFA8C | applyOrderClear | empties the stack (+0x754 = 0), clears the target (0x472464), stops the navigator |
| 0x4AFDF0 | applyOrderSpeed | +0x740 = event **+0x30**; also the navigator speed unless the navigator is busy |
| 0x4AFC2C | applyOrderFormation | if this vehicle is the leader (bit 0x4000000), sends an OrderFormation to every other group member that has flag 0x200 at +0x48 with slot numbers 1, 2, 3…; otherwise re-forms itself on the stored leader |
| 0x4AFEAC | applyOrderRotation | like the leader case of Formation: reassigns slots to the whole group |
| 0x4B035C | applyOrderAcknowledge | only plays radio message 2 |
| 0x47B770 | Vehicle::radioMessage(id, …) | squad chatter played when an order comes from `orderSquadMate` (event +0x20): 2 general acknowledgement, 10 formation, 12 retreat, 17/18 hold fire on/off, 20/21 shutdown on/off |

**Corrections to the table above:**
- Speed's level is read from event **+0x30**, not +0x2C.
- Booleans are read from **+0x2C**.
- Guard and Retreat take their point from a pointer at +0x2C (three floats) when one is given, otherwise from the target object at +0x28.

**Open:**
- the Flyer and Turret handlers;
- 0x47728C, 0x47D798, 0x47F68C (the AI building its own orders);
- the attack-distance table format at 0x748EB8.

## Event type table

`event_types.csv` lists all 70 `SimEvent` subclasses with their type ids. They were recovered
from each class's constructor: the vtable store followed by the `type` store at +4. The
Darkstar ids 0x400–0x428 match `simEvDcl.h` in the Tribes source (e.g. 0x401 =
SimMessageEventType). From 0x433 upward they are Starsiege's own (e.g. 0x433 SimDamageEvent,
0x455 LocalNavigationArrivedEvent, 0x464 IssueOrderEvent, 0x475 CameraLockFocusEvent).
`event_dispatch.csv` gives each case of the `processEvent` switch for Vehicle, Herc, Tank,
Flyer, Turret and StaticShape. It is produced by `scripts/decode_event_switch.py`, which runs
the compiler's compare chains and jump tables with each type id as input.

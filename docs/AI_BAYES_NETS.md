# Starsiege AI decision networks (`.ai` files)

Status: format fully parsed for all 9 shipped files. The inference routine, the per-tick AI loop, every evidence formula of the maneuver and retreat nets, the retreat decision, and the data commands that name the nets are decoded. Sources: the Ghidra 12.2 decompilation of the 1.004 exe, plus disassembly where Ghidra's x87 output was unreliable (2026-11-16).
Everything here is a reconstruction from the data files and the 1.004 binary, not original source.

## Where the files are
`extras/AI/*.ai` in the community install (C:\DynamixStarsiege), probably also inside a game .vol:

| file | nodes | used for |
|---|---|---|
| hercfire.ai (tankfire.ai, same 584-byte size, not yet read) | 6 | per-weapon "fire now?" net |
| turretfire.ai | 6 | turret fire net (same nodes, different parent wiring) |
| hercmaneuver.ai, tankmaneuver.ai | 17 | choose a combat maneuver (the two files are byte-identical) |
| flyermaneuver.ai | 17 | flyer variant: different probabilities and a 3-state Fitness node. **Not loaded by any stock data block** (every flyer uses `flyerAI("")`) |
| hercretreat.ai (tankretreat.ai, same 498-byte size, not yet read) | 4 | retreat decision |
| targetpart.ai | 4 | which part of the target to aim at |

The data scripts name them with `hercAI("hercFire.ai","targetPart.ai","hercManeuver.ai","hercRetreat.ai")` and the matching `tankAI(...)`. Missions name turret nets directly (for example `turretFire.ai`).

## What they are
They are small **Bayesian networks**. The engine classes are in RTTI: `BayesNet` (tag `BNET`), `BayesNode`, `ChanceNode` (tag `BNOD`, derived from BayesNode), and `ResourceTypeBayesNet` (the `.ai` resource type). They are registered by the static initializer at 0x6C4938.

Each node has named states and a probability table conditioned on its parents. Evidence nodes ("Skill", "Taking Fire", "Weapons / Ammo"...) have a flat table of 1.0. Decision nodes have one state (circle, flank, snipe, ram, retreat, Fire...), and their table gives the weight of that action for each combination of parent states.

## File layout (little-endian)
```
"BNET" u32 size  u32 0  u32 nextId  u32 k  k*u32 (zero)  u32 nodeCount
repeat nodeCount:
  "BNOD" u32 size  u32 0  u32 id  4*u32 editor rect
         u32 len, name\0
         u32 nParents, nParents*u32 parent ids
         u32 nStates, nStates*(u32 len, name\0, u32 stateId, u32 0)
         u32 nProbs, nProbs*f32
  record padded to an even size (the last one in the file may lack the pad byte)
```
nProbs = product of the parents' state counts × the node's own state count. The ids start at 10001. The editor rect suggests a graphical network editor was used to make them.

Parser: `scripts/parse_ai_bnet.py file...`. A full dump is in `ai_networks.txt`.

## Networks in brief
- **Fire** (herc/tank): `Fire` ← (Target Range, Target Locked, Weapon Status); `Target Locked` ← Weapon Locked. In turretfire, Target Locked ← (Weapon Locked, Turret Locked). All tables are 1.0, so in effect this is an AND of the conditions.
- **Maneuver**: evidence nodes are Have you targeted, Skill (Veteran/Rookie), Number of Targetuers (1/2/n; spelled this way in the data), Taking Fire, Angle of Attack (Frontal/Behind), Agressiveness, Weapons / Ammo, and Vehicle Damage (Hi/Med/Lo). There are derived nodes Detection / Distance and Fitness for Combat. Actions are circle, flank, zigzag, straightstop, snipe, straffe, and ram. For example, ZigZag weight is 1.0 when taking fire and 0 otherwise.
- **Retreat**: retreat ← (Agressiveness, Weapons Status, Fit for Duty). The weight runs from 0.0 (aggressive, armed, fit) up to 1.0.
- **Target part**: Targeted Part (LeftBody/RightBody/Body/Weapon/Random) ← (Skill, Target Has Weapons, Targets Side Facing You).

`maneuverName` (0x42F8B0) maps the maneuver id at pilot+0xE4: 0 No Maneuver, 1 StraightIn, 2 Snipe, 3 Ram, 4 Strafe, 5 Flank, 6 Circle, 7 Formation. ZigZag is not a maneuver; it is a separate on/off flag.

The 4-dword "editor rect" in each node fits the BayWatch Bayesian-network editor whose dialogs are linked into the exe (README §1).

## Engine side (1.004 addresses)
| addr | proposed name | evidence |
|---|---|---|
| 0x6C478C | BayesNetInstance::BayesNetInstance (name guessed) | 0x14-byte object; holds a Resource<BayesNet> at +0x10 and one value slot per node |
| 0x6C483C | ~BayesNetInstance | unlocks the resource |
| 0x6C48AC | BayesNetInstance::bindState(inst, stateName, float* var) | stricmp over all state names; on a match it points that state's slot at `var`, a field of the vehicle |
| 0x47CDF0 | Vehicle::loadAIData | passes data-block strings at +0x90/+0xB0/+0xD0/+0xF0 to the four loaders |
| 0x47E728 | Vehicle::loadFireAI | one instance per weapon mount, kept in the mount array at +0x82C (stride 0x38, instance at +0x34) |
| 0x47E910 | Vehicle::loadTargetPartAI | instance at Vehicle+0x768 |
| 0x47EAE4 | Vehicle::loadManeuverAI | instance at +0x76C; binds the state names into fields +0x764…+0x7EC |
| 0x47EE80 | Vehicle::loadRetreatAI | instance at +0x770 |
| 0x448A30 | Turret::loadFireAI | same binding as the vehicle fire net |

The vehicle data block (+0x204) holds four 32-byte AI file names at +0x90, +0xB0, +0xD0 and +0xF0. They are set by the data commands `hercAI` / `tankAI` / `FlyerAI`, whose arguments are fire, target part, maneuver and retreat in that order (`DEFINITION_USAGE.md`).

## How a net is evaluated
Each state of each node owns one value slot in the instance. A slot is a pointer, initially pointing at its own float. `bindState` re-points it at a float field of the vehicle. Reading or writing a state's probability therefore reads or writes the vehicle field directly. The vehicle code fills the evidence fields, calls evaluate, then reads the action fields.

| addr | proposed name | what it does |
|---|---|---|
| 0x6C489C | BayesNetInstance::evaluate | calls BayesNet::evaluate(net, this) |
| 0x6C46A0 | BayesNet::evaluate(net, inst) | makes `inst` current (net+8), calls vfunc +0x34 (slot 13) on every node in the sorted order |
| 0x6C46DC | BayesNet::sortNodes | depth-first walk, so parents come before children (a topological sort) |
| 0x6C3A50 | BayesNode::visitSorted | the recursive step of that walk |
| 0x6C4FFC | ChanceNode::evaluate (slot 13) | for each state not flagged as evidence (bit 0 of state+8), P(state) = sum over all parent-state combinations of the table entry times the product of the parents' current P values |
| 0x6C5060 | ChanceNode::sumOverParents | the recursion over parents for that sum |
| 0x6C4048 / 0x6C4014 | ChanceNode::get/setStateValue | read / write `*slot` |
| 0x6C4F18, 0x6C4F60 | ChanceNode::setTableEntry | write one table entry by parent-state index |
| 0x6C3768 | BayesNode::~BayesNode | resets the vtable, frees the node's arrays and, with flag 1, the node |
| 0x6C5274 / 0x6C52D8 / 0x6C5328 | BayWatch editor window ctor / dtor / create | window titled "Bayesian Network Editor" |

This is a single forward pass that treats parents as independent: exact only for nets with no shared ancestors, not general belief propagation. Evidence values are probabilities supplied by the game (soft evidence).

## The AI think loop (0x47D2BC, `Vehicle::aiThink`)
Each tick, several 32-bit shift registers (+0x884, +0x894, +0x8A4, +0x8B4, +0x8E4) are shifted right one bit. A routine runs on the ticks where the bit shifted out is 1, so each register is a repeating schedule (very likely loaded from the Pilot `targetFreq`/`fireFreq`/… fields; not yet traced). In order:
1. `aiUpdateTarget` (0x47F68C): picks a target (0x47F834), pushes an Attack order when it changes, then makes the **retreat decision** (below).
2. 0x480494 (not decoded).
3. `aiChooseTargetPart` (0x47FEFC) and 0x47DA60.
4. `aiFireWeapons` (0x47E1E8).
5. `aiUpdateManeuver` (0x4B0C7C) → `aiChooseManeuver` (0x4804F8). A changed maneuver is stored in the pilot (0x4287B4).

## Maneuver evidence (0x4804F8), exact formulas
All values are written straight into the bound net states. "1 − x" pairs are written explicitly.

| state(s) | field | formula |
|---|---|---|
| TFYes / TFNo | +0x77C / +0x780 | t = seconds since the timer at +0x8E8 was started (0x47CDC0 returns its elapsed time; presumably restarted when hit). TFYes = 1 − 0.1·t if t < 10, else 0 |
| Veteran / Rookie | +0x7E8 / +0x7EC | pilot `skill` (pilot+0xF0) / 1 − skill |
| AgrHi / AgrLo | +0x798 / +0x79C | pilot `aggressiveness` (pilot+0xF8) / 1 − it |
| imArmed / imUnarmed (retreat net) | +0x7BC / +0x7C0 | (count at weapon array+0x4C ÷ mount count) × Σ over own mounts of readiness, where readiness = ammo/maxAmmo for ammo weapons (+0x1A0/+0x1A4) and 0x49BDAC (an energy-weapon value) otherwise. The sum is **not** averaged, so it can exceed 1 |
| armed / unarmed | +0x7B4 / +0x7B8 | the same sum over the **target's** mounts, times `1 / n` computed with **integer** division (`idiv`) |
| DmgHi / DmgMed / DmgLo | +0x7C4 / +0x7C8 / +0x7CC | d = 1 − 0x4C1690(target) (target damage). Piecewise ramps with breakpoints 0.33, 0.5, 0.67 (see "Bugs") |
| Targetuers1 / 2 / n | +0x78C / +0x790 / +0x794 | one-hot on 0x4C1A68's count: 0 → first, 1 → second, ≥2 → third |
| Frontal / Behind | +0x7AC / +0x7B0 | from the cosine between the target's facing and the line to this vehicle; the complement goes to the other state |
| TrgtYes / TrgtNo | +0x774 / +0x778 | 1 if the current target is in this vehicle's list at +0x328 (count +0x31C), probably the vehicles targeting this one |
| Detected / Undetected | +0x788 / +0x784 | 0.5·Frontal + 0.5·TrgtYes / 1 − that |
| fitHi / fitLo | +0x7A0 / +0x7A8 | 0x4C1690(self) / 1 − it, written **after** the maneuver net is evaluated |

Then the net is evaluated and the outputs are adjusted:
- **Ram** (+0x7DC) = −1000 when the target is not a vehicle (target+0x48 bit 0x200 clear).
- **Snipe** (+0x7D8) × 3 when the target is a vehicle, this vehicle has flag +0x5D8 bit 0x80, the target's pilot is not itself sniping, and a target angle test passes (constant 0.384 rad ≈ 22°, function 0x6D04E8).
- **Snipe** = −1000 when the target is beyond this vehicle's weapon range (0x49ACEC).
- **Choice:** argmax of Circle 6, Flank 5, Snipe 2, Ram 3, Strafe 4. StraightIn (+0x7E4) gives id 1 if it beats the best, but it does not raise the bar.
- **Overrides:** imUnarmed == 1 (no ammo or charge left) forces **Ram**. Artillery vehicles force **Snipe** and clear zigzag.
- **Zigzag** is on when +0x764 > 0.5 (0x43006C).

"Artillery" is the vehicle-definition byte +0x110, set by the data command **`vehicleArtillery`** (DatPlugin case 0x14). It also routes firing through 0x47B6CC (the code that sends `ArtilleryOutOfAmmo`) and disables retreat.

## Retreat decision (0x47F68C)
After choosing a target: if the vehicle is **not** artillery and has a target, it evaluates the retreat net (0x480D24). The net reads AgrHi/AgrLo, imArmed/imUnarmed and fitHi/fitLo as last written by `aiChooseManeuver`. If **P(retreat) > 0.6** (double constant at 0x47F82C), it pushes an `OrderRetreat` (order flag 0x20, no target point) and plays radio message 0x1C.

## Fire evidence (per weapon mount, mount record at +0x82C + i·0x38)
| state | field | set by | formula |
|---|---|---|---|
| Range | +0x1C | 0x47E388 | min(1, maxRange / distance + 0.5); maxRange is weapon data +0x194→+0x6C |
| Weapon Lock | +0x20 | 0x47E444 | 1 for weapons without weapon-data flag +0xD5. Otherwise 1 when the time since the last shot (+0x84) is at least weapon data +0x12C, else 0. Despite the name, this looks like a reload/lock-delay test |
| Weapon Ready | +0x24 | 0x47F018 | 0 unless the weapon is usable (+0x58), off cooldown and the mount is enabled (+0x30). Otherwise a sum of terms: 1 − distance/maxRange, ammo fraction (when weapon data +0xD4 is set), and an energy term. It is forced to −10000 when the aim cosine is negative. The x87 code is only partly decoded |
| Fire | +0x28 | net output | fire when > 0.5 (constant 0x47E384) |

## Bugs and quirks (inferred from the code, not tested in game)
- **Target "armed" evidence is almost always 0.** The per-weapon weight is `1 / n` in integer arithmetic, which is 0 for any target with two or more weapons. So "armed" ≈ 0 and "unarmed" ≈ 1 for nearly every enemy, and the maneuver net behaves as if targets were unarmed. Confidence 75: the `idiv` is unambiguous.
- **Own armed evidence is not normalised.** imArmed is a sum over mounts, so a fully loaded multi-weapon vehicle gets imArmed > 1 and imUnarmed < 0 (confidence 60; depends on what +0x4C counts).
- **Damage ramp between 0.33 and 0.5:** DmgMed = 0.5·(1 − 6(d − 0.5)) + 0.5 goes above 1 (1.51 at d = 0.33). In this branch DmgLo is computed from its own stale value from the previous tick (`1 − DmgLo`), unlike the other three branches. Probably a copy-paste slip (confidence 60).
- **fitHi lags one evaluation:** it is updated after the maneuver net runs, so the maneuver net always sees the previous value.
- **Skill or aggressiveness above 1.0** (some campaign pilots use 2.0) gives P = 2 and −1 for the two states, pushing outputs outside 0–1 (confidence 60).
- **flyermaneuver.ai is unused** by the stock data (every flyer passes an empty name to `flyerAI`).

## Open
- The full x87 arithmetic of 0x47F018 (Weapon Ready), and what 0x4C1690, 0x4C1A68 and 0x49BDAC return exactly (health fraction, attacker count and energy readiness are the working guesses).
- How the Pilot frequency fields fill the shift-register schedules in `aiThink`; and the routines 0x480494 and 0x47DA60.

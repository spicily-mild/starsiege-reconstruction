# weapbtail (Weapon file B tail), 2026-11-30, matcher

Swaps copy: work/weapbtail/swaps.txt (adds p24, p25, p26). Gate (check_state) NOT run, as briefed; swap_preflight PASS for all three.

## Parts
| part | range | functions | verdict |
|---|---|---|---|
| Weapon_p24.cpp | 0x49a00c-0x49a170 | WeaponArrayMountEvent getClass 0x49a00c, read 0x49a014, write 0x49a070, unpack 0x49a0d8 | 4 EXACT |
| Weapon_p25.cpp | 0x49a1b4-0x49a310 | Weapon::setEffectList 0x49a1b4 (48 B), WeaponEffectList::init 0x49a1e4 (300 B) | 2 EXACT |
| Weapon_p26.cpp | 0x49a618-0x49a6b8 | WeaponEffectList::remove 0x49a618, ~WeaponEffectList 0x49a670 | 2 EXACT |
| Weapon_p27.cpp (not swapped) | 0x49a310-0x49a5f0 | WeaponEffectList::update 0x49a310 (736 B) | functional (-S identical; 9 bytes differ: bool in dl instead of al, final copy via ecx instead of edx) |

Evidence/names (all GUESSES 0.3 unless noted; sources.py shows Weapon.h already guessed WeaponEffectList and setEffectList):
- unpack: findObject(0x273)=PlayerManager (dynamic_cast), findClient(ps->getId()), `SimObject *obj = pr->playerObj; if (obj) address.set(obj)` (the local is needed: with `pr->playerObj` twice the load goes to ecx), then two ints. Needed the inline helper `findPM` as in chatScheduler_p0.cpp (the spilled arguments).
- 0x49a5f0 (swapped twin CMDConsole_g::addConsumer) is really "append a weapon to WeaponEffectList::weapons (+4)"; p25 calls it by the twin's name through casts (`CMDConsole_g`), the only way to keep the relink name (name_conflicts: 0 UNRESOLVED, no TWO-NAMES for it).
- WeaponEffectList is a random-walk generator: jitter[4] += drift[4]*dt; at nextTime new random drift (getFloat(-1,1)*(1-calm)), one axis forced to +-1 (Random::getInt(0,5), 6 cases), drift -= jitter, normalised by len = (4.0L/3.0L)*sqrt(sum of drift[1..3]^2), nextTime = now+len. Constants in text after each function (0x49a300, 0x49a5d0) are the compiler's float pool. Random at 0x7204c4 is a global default-seeded (0x8377) Random, initialised by static init 0x49a6b8.
- Compiler notes: `Random::getFloat(-1,1)` and `getInt(0,5)` (not getInt(5)) are the Tribes inlines (register copies of range); a long double literal 1.3333333333333333333L gets a wrong low mantissa byte (...a8), `(4.0L / 3.0L)` gives retail's 0xaaaaaaaaaaaaaaab; `if ((a = b) != 0)` vs separate store/if: use `effects = l; if (effects)`.

## Header change REQUEST (Weapon.h; the `headers` teammate was not reachable)
I used a TEMPORARY copy recon/include/Weapon_wb.h (new file; includes in p25/p26/p27 and nothing else). Please apply its diff to Weapon.h (`diff recon/include/Weapon.h recon/include/Weapon_wb.h`) and then change the three includes to "Weapon.h" and delete Weapon_wb.h: Weapon::effects (+0x1cc) type WeaponEffectList*; WeaponEffectList: `float calm +0x14, jitter[4] +0x18, drift[4] +0x28, nextTime +0x38, lastTime +0x3c`, members `update()` and `remove(Weapon*)`. Weapon_p24.cpp includes Weapon.h as it is (no change needed). Weapon_c.cpp was NOT extended with these functions (they need the header change to compile); the lead may append p24-p27 after it.

## Not worked (tail 0x49a6b8-0x49a95c), what is known
- 0x49a6b8 (104 B) static init: Random(0x8377) at 0x7204c4, Vector at 0x7208c0 (ctor 0x402558, blocksize 5; Weapon.h splits it into weaponDataCount/weaponDataList), TaggedClass<WeaponArrayMountEvent> t at 0x6c7860 (tag 'WAME' 0x454d4157, 0x44a), atexit registration. Compiler-generated from the globals `Random`, `Vector<WeaponData*>`, `Persistent::TaggedClass<WeaponArrayMountEvent> t(0x44a)`; 0x49a720 is its exit function (~AbstractTaggedClass, vector dtor).
- 0x49a73c (120 B) is DATA in text (RTTI string/ descriptor of TaggedClass<WeaponArrayMountEvent>), 0x49a7b4 (88 B) the TaggedClass create function (new WeaponArrayMountEvent, inline ctor: type 0x44a, flags 1|8, SimAddress), 0x49a80c/0x49a828/0x49a830 TaggedClass slots/ initPersistFields, 0x49a8f4 descriptors: all template instances/compiler tail. Not written: they need the whole file's data (vtable 0x6b90e8 holds in another section; class statics 0x6c7860..0x6c7930 must follow code order) and a header for `t`. The file end before 0x49a95c is unconfirmed (hint 0x49a8f4 block of type descriptors Weapon, ESPluginInstance; 0x49a95c starts the Herc float file per the lead).
- Counts: written 9 / exact 8 (swappable) / functional 1 / DIFF 0 / not written the tail above.

## Lab proposals
none

```records
class_run:
  file: Weapon file B tail (WeaponArrayMountEvent persist, WeaponEffectList)
  retail_range: 0x49a00c-0x49a6b8
  runs: weapbtail 2026-11-30
  written: 9
  exact_swapped: 0
  exact_waiting: 8
  functional: 1
  diff: 0
  left: 0x49a6b8-0x49a95c static init, TaggedClass instances, descriptors (compiler tail)
  report: recon/notes/reports/weapbtail_2026-11-30.md
quirk:
  text: A long double literal (1.3333333333333333333L) assembles with a wrong low mantissa byte; (4.0L / 3.0L) gives the exact 64-bit mantissa 0xaaaaaaaaaaaaaaab.
  files: recon/program/code/Weapon_p27.cpp
log:
  session: weapbtail 2026-11-30
  text: Weapon file B tail: p24 (WeaponArrayMountEvent persist, 4 functions), p25 (setEffectList, WeaponEffectList::init), p26 (remove, destructor) exact and preflight PASS; update 0x49a310 functional (Weapon_p27.cpp); header request for WeaponEffectList fields (temporary Weapon_wb.h).
```

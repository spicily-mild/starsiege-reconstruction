# arrayctrl, 2026-12-03 (SimGui::ArrayCtrl 0x4d5324)

Result: NOT SWAPPABLE as a part; no file written (probe files removed).

## What 0x4d5324 is
- Deleting destructor `SimGui::ArrayCtrl::~ArrayCtrl` (vtable slot 7), only 0x25 B (0x4d5324-0x4d5348): `test ebx; call Control::~Control(edx=0); test esi,1; operator delete`.
  The listed 472 B is the function plus type-descriptor data (0x4d5349-0x4d54fc, e.g. "SimGui::HudSimpleText::ResourceSet" text at 0x4d537d).
- Neighbours 0x4d51bc (ScrollCtrl), 0x4d5204 (PaletteCtrl), 0x4d529c (TextWrap) are the same kind: one communal block (compiler-generated dtors and descriptors) of a 1999 TU that
  instantiates these classes; split_map.csv rows 704-706. tools/swaps.txt has no line covering them. Not the ctor file: work/m4/simGuiArrayCtrl.obj
  has the ctor but its prep.log lists `@SimGui@ArrayCtrl@$bdtr$qqrv` as an external now public in the delinked parts.
- Tribes declares no destructor; no vptr stores in retail = implicit (compiler-generated) dtor.

## Tried (two rounds)
1. Explicit out-of-line `virtual ~ArrayCtrl(){}` (private header copy): compiles to 50 B with two vptr stores, 15.3% (funcdiff); wrong shape, retail has none.
2. Implicit dtor (ctor defined, `ArrayCtrl a; delete new ArrayCtrl;`): the dtor is a communal (not in try_func's symbol list, so unmeasurable per function) and expanded inline.
Conclusion: the function is a communal of a TU not yet identified (which defines the chain ScrollCtrl/PaletteCtrl/TextWrap/ArrayCtrl dtors); it can only be placed as part of that file's communal tail.

## Lab proposals
none

```records
not_run
  range: 0x4d5324-0x4d54fc
  name: SimGui::ArrayCtrl deleting dtor
  why: implicit communal dtor (0x25 B) plus descriptor data inside the communal block 0x4d51bc-0x4d54fc of an unidentified 1999 TU; not a function of any file we own
log
  session: arrayctrl 2026-12-03
  text: ArrayCtrl 0x4d5324 = compiler-generated deleting dtor (no vptr stores; explicit dtor gives 15.3% funcdiff.py); belongs to a communal tail with ~ScrollCtrl 0x4d51bc, ~PaletteCtrl 0x4d5204, ~TextWrap 0x4d529c
```

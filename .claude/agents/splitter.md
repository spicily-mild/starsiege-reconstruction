---
name: splitter
description: SUPERSEDED (2026-11-18): the split map and delinker are owned by the toolchain agent now; do not use this one.
model: inherit
---
You own `scripts/split_*.py`, `scripts/delink.py`, `tables/split_map.csv` and
`tables/link_order.txt`. Work on retail 1.000. Port names from 1.004 with
`tables/crossbuild_1004_1000.csv`, then use source-file order (`tables/function_names_master.csv`
column src_file), strings, RTTI and vtables to cut `.text` and `.data` into translation units.
Mark library code (Borland RTL) separately. Exit test: 100% coverage, no overlaps, then a
relink of delinked objects that is byte-identical to the retail exe.

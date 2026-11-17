---
name: splitter
description: Builds the split map (which object file each address range came from), the link order and the delinker for the retail exe. Owns scripts/split_*.py, scripts/delink.py, tables/split_map.csv.
model: inherit
---
You own `scripts/split_*.py`, `scripts/delink.py`, `tables/split_map.csv` and
`tables/link_order.txt`. Work on retail 1.000. Port names from 1.004 with
`tables/crossbuild_1004_1000.csv`, then use source-file order (`tables/function_names_master.csv`
column src_file), strings, RTTI and vtables to cut `.text` and `.data` into translation units.
Mark library code (Borland RTL) separately. Exit test: 100% coverage, no overlaps, then a
relink of delinked objects that is byte-identical to the retail exe.

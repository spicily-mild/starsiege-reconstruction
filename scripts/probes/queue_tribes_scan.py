#!/usr/bin/env python3
"""Which rows of the Starsiege-only class queue are really Tribes files? (W-062 follow-up, 144th, 2026-12-01)
Why: back-ports make about 5x the bytes per 1,000 cost units of a class run (skill parallel-run section 7), and wave_items.py checks
the Tribes name only for the rows it takes. This runs tribes_relatives.same_name_files over EVERY open queue row (each class of a
'+' label) and prints the rows with a hit, the Tribes file, whether a recon file of that base name exists and whether it is swapped.
A hit is a lead (same_name_gate.py: right 89 times of 90), not a file bound: read the Tribes file before a wave takes the row.
First run (144th, 2026-12-01, after the irc-prefix fix; one round): 193 rows, 28 hits (15,876 B open). Nearly all are known: swapped parts
of the same Tribes file, or emitted inline functions labelled with a base class (SimGui::Control, SimpleText, ArrayCtrl: noise); two were
items of the 2026-12-01b wave (FearGuiScrollCtrl, fearGuiIRCActiveTextEdit). FearGuiArrayCtrl.cpp and FearGuiSimpleText.cpp are absent in
1.000 (none of their strings "FGArray::addEntry", "sf_black_6.pft", "Button4.wav" in the exe). ONE new lead: SimGui::GuiPaletteCtrl
0x4e12e4.. (412 B open) = FearGuiPaletteCtrl.cpp (FGPaletteCtrl::loadPalette; the body Tribes comments out is live in retail, "GUI::NoPalTrans").
usage (repo root): python3 -I scripts/probes/queue_tribes_scan.py [--all]   (--all: also rows whose open bytes are under 100)"""
import os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(ROOT); sys.path.insert(0, ROOT + '/scripts')
import class_queue as CQ, tribes_relatives as TR
swapped = set()
for l in open('tools/swaps.txt', encoding='utf-8', errors='replace'):
    m = re.search(r'recon/\S+/(\w+)\.(cpp|asm)', l)
    if m and not l.lstrip().startswith('#'): swapped.add(re.sub(r'_p\w+$', '', m.group(1)).lower())
recon = {}
for d, _, fs in os.walk('recon'):
    for f in fs:
        if f.endswith('.cpp'): recon.setdefault(re.sub(r'_p\w+$', '', f[:-4]).lower(), os.path.join(d, f))
ranked, _, _ = CQ.ranking()
n = hits = 0; tot = 0
for row in ranked:
    cls, nb, lo, hi = row[1], row[3], row[8], row[9]
    if nb < 100 and '--all' not in sys.argv: continue
    n += 1
    for c in re.sub(r' \[.*\]$', '', cls).split('+'):
        for p in TR.same_name_files(c):
            b = os.path.basename(p)[:-4].lower(); hits += 1; tot += nb
            st = 'SWAPPED parts exist' if b in swapped else ('recon file, not swapped: ' + recon[b] if b in recon else 'NOT PORTED')
            print('%-44s %6d B 0x%x-0x%x  %-48s %s' % (c[:44], nb, lo, hi, p, st))
print('rows looked at: %d (open >= 100 B unless --all); rows with a Tribes file of the same name: %d (%d B open)' % (n, hits, tot))
print('left out: queue rows under 100 B open (use --all); classes named unlike their Tribes file (no hit says nothing)')

#!/usr/bin/env python3
"""Gate (d) of scripts/wave_items.py (2026-11-27): its `range` and its Tribes check against the hand-made args files of earlier waves.
1. range: for every item of recon/notes/classruns_*_args.json whose brief names an RTTI class (work/briefs/<CLASS>.md), the tool's
   range (scripts/file_bounds.py CLASS, `file, at least`: what make_brief.py prints in the brief) against the item's `range`.
   The lead wrote those ranges from the briefs of their day and corrected some by hand, and the swaps list has grown since (file_bounds
   reads the swapped neighbours), so a difference is not always the tool's fault: each one is printed.
2. Tribes check: tribes_relatives.same_name_files on the classes of the 77th session's five items (truth by hand: ircban's two files are
   Tribes files and went in as back-ports; shapeview has tribes/program/code/fearGuiShapeView.cpp; aiman, button, savegame have none).
usage (repo root): python3 -I scripts/probes/wave_items_gate.py
Score 2026-11-27: 31 items in six args files, 3 without a class brief (datreg, aiman, savegame: not compared), 28 compared: range
equal for 17, start equal 20, end equal 23. The 11 that differ (camwp, recdel, hudmgr, ircconn, actev, fearplug, chatsch, combo, netstats,
button, ircban) were NOT examined one by one: all eleven files have been worked since their args file was written (swapped parts change
what file_bounds.py sees), and ircban's range was set by hand to span two Tribes files. So this measures the tool against the lead's
hand ranges with a moved ground: a lower bound of 61%, not a proof. Tribes check: 5 of 5."""
import csv, glob, json, os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(ROOT); sys.path.insert(0, ROOT + '/scripts')
import wave_items as W, tribes_relatives as TR
rtti = {r['name'] for r in csv.DictReader(open('tables/rtti_classes_retail.csv', newline='', encoding='utf-8', errors='replace'))}
n = eq = s_eq = e_eq = 0
for f in sorted(glob.glob('recon/notes/classruns_*_args.json')):
    d = json.load(open(f))
    for it in d.get('items', []):
        b = os.path.basename(it['brief'])[:-3]
        cls = next((c for c in (b, b.replace('_', '::'), b.replace('_', '::', 1)) if c in rtti), None)
        if not cls: print('%-10s %-9s no class brief (%s): not compared' % (f[23:33], it['name'], b[:40])); continue
        least, _ = W.bounds(cls)
        if not least: print('%-10s %-9s file_bounds.py gives no range for %s' % (f[23:33], it['name'], cls)); continue
        mine = W.hx(*least); n += 1; eq += mine == it['range']; s_eq += mine.split('-')[0] == it['range'].split('-')[0]; e_eq += mine.split('-')[1] == it['range'].split('-')[1]
        print('%-10s %-9s %-34s args %s  tool %s  %s' % (f[23:33], it['name'], cls[:34], it['range'], mine, 'equal' if mine == it['range'] else 'DIFFERS'))
print('range: %d items compared, equal %d, start equal %d, end equal %d' % (n, eq, s_eq, e_eq))
truth = {'SimGui::GuiIRCBanControl': 'fearGuiIRCBanControl.cpp', 'SimGui::GuiIRCChannelPropsControl': 'fearGuiIRCChannelPropsCtrl.cpp', 'SimGui::GuiShapeView': 'fearGuiShapeView.cpp',
         'SimGui::GuiButton': None, 'SaveGame::Pilot': None}
ok = 0
for c, t in truth.items():
    got = [os.path.basename(x) for x in TR.same_name_files(c) if '/program/' in x or t is None]
    good = (t in got) if t else not got; ok += good
    print('Tribes check %-36s want %-32s got %s  %s' % (c, t or 'none', ', '.join(got) or 'none', 'ok' if good else 'MISS'))
print('Tribes check: %d of %d' % (ok, len(truth)))

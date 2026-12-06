#!/bin/sh
# 190th: the lead's own re-run of every new tool's gate and tables, after the verifiers' fixes and the funcdiff adoption
cd /home/olli/claude/transfer/linux_kit/starsiege
echo "=== quirk_triggers --gate"; SS_WORK=work/t190/quirk_triggers .venv/bin/python -I scripts/quirk_triggers.py --gate > work/t190/lead/gate_quirks.log 2>&1; grep -i "C141\|median\|recall\|rules\|above" work/t190/lead/gate_quirks.log | cut -c1-220 | head -30
echo "=== target_sweep swapped (gate truth 1)"; SS_WORK=work/t190/target_sweep .venv/bin/python -I scripts/target_sweep.py --tier swapped --every 33 2>&1 | tail -7 | cut -c1-220
echo "=== target_sweep all"; SS_WORK=work/t190/target_sweep .venv/bin/python -I scripts/target_sweep.py --tier all 2>&1 | tail -16 | cut -c1-220
echo "=== rettype fixture"; python3 -I scripts/probes/rettype_scan.py --root work/t190/rettype_scan/fixture --csv work/t190/lead/rt_fixture.csv 2>&1 | tail -4 | cut -c1-220
echo "=== rettype real"; python3 -I scripts/probes/rettype_scan.py 2>&1 | tail -3 | cut -c1-300
echo "=== draft_classes functional"; SS_WORK=work/t190/draft_classes python3 -I scripts/draft_classes.py --functional 2>&1 | tail -12 | cut -c1-220
echo "=== draft_classes default"; SS_WORK=work/t190/draft_classes python3 -I scripts/draft_classes.py 2>&1 | tail -12 | cut -c1-220
echo "=== second tier"; .venv/bin/python -I scripts/second_tier.py 2>&1 | tail -2 | cut -c1-220
echo "=== done"

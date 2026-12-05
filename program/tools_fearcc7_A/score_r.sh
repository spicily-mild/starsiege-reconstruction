#!/bin/bash
# score.sh for parallel batches (fearcc4, 2026-12-04): scores against a PRIVATE copy of the case bodies, $SS_WORK/code/fearCC (a real
# folder, made from recon/program/code/fearCC on the first run, never re-copied), so agents working other cases at the same time cannot
# break this compile. Edit $SS_WORK/code/fearCC/NNN_*.inc; at the end copy ONLY your own .inc files back with
#   recon/program/tools_cc_skel/score_private.sh --publish NNN [NNN...]   (copies $SS_WORK/code/fearCC/NNN_*.inc over the recon ones)
# LEAD: publish each batch with its OWN list of NNN (fearcc4: a list from `diff -r` also held the files other batches had just published,
# and their stale copies went back over them).
# usage (repo root, SS_WORK set): score_private.sh [--case VALUE] [--all]
set -e
cd /home/olli/claude/transfer/linux_kit/starsiege
: "${SS_WORK:?set SS_WORK to your own folder}"
mkdir -p $SS_WORK/code
if [ -L $SS_WORK/code/fearCC ]; then rm $SS_WORK/code/fearCC; fi
if [ ! -d $SS_WORK/code/fearCC ]; then cp -r recon/program/code/fearCC $SS_WORK/code/fearCC; echo "private copy made: $SS_WORK/code/fearCC"; fi
if [ "$1" = "--publish" ]; then shift; for n in "$@"; do f=$(ls $SS_WORK/code/fearCC/${n}_*.inc); cp "$f" recon/program/code/fearCC/; cmp "$f" recon/program/code/fearCC/$(basename "$f") && echo "published $(basename "$f")"; done; exit 0; fi
sed 's|^   bool flag = false;.*|&\n   if (id == 0x7fffffff) scoreTouch(\&clientManager, \&serverManager, \&pm, \&clientPM, \&serverPM, \&flag);   // SCORING COPY ONLY|; s|^const char \*ESBasePlugin::consoleCallback|void scoreTouch(void *, void *, void *, void *, void *, void *);\n&|' recon/program/code/fearPlugin_cc.cpp > $SS_WORK/code/fearPlugin_cc.cpp
sed -i 's|^const char \*ESBasePlugin::consoleCallback|#pragma option -r-\n&|' $SS_WORK/code/fearPlugin_cc.cpp
.venv/bin/python -I scripts/try_func.py $SS_WORK/code/fearPlugin_cc.cpp consoleCallback 0x4afd38 | head -3
.venv/bin/python -I scripts/switch_cases.py $SS_WORK/tf/fearPlugin_cc.obj @ESBasePlugin@consoleCallback 0x4afd38 --frame --regs --ids recon/program/code/fearPlugin.cpp "$@" | grep -v MISSING

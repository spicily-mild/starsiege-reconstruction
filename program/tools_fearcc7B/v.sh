#!/bin/bash
# usage: v.sh 'sed-expr' : applies sed to the private 077 inc (backup 077.orig), scores case 61 (row + number of diff lines)
cd "$(dirname "$0")/../../.."
f=$(ls $SS_WORK/code/fearCC/077_*.inc); [ -f $f.orig ] || cp $f $f.orig
cp $f.orig $f; [ -n "$1" ] && sed -i -E "$1" $f
recon/program/tools_cc_skel/score_private.sh --all > $SS_WORK/last.txt 2>&1
grep -E "^ *(61|141|142|143)[ ]" $SS_WORK/last.txt | head -5; head -1 $SS_WORK/last.txt; grep -c . $SS_WORK/last.txt

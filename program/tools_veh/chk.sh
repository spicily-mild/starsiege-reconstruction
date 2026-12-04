#!/bin/bash
# usage: chk.sh OUTFILE  (run from work/ with SS_WORK set): port_file verdict lines of all veh files
out=$1; : > $out
for f in Weapon_p1 esDamage_p2 esDamage_p2.new herc_p1 herc_p1.new herc_p1.new2 herc_p2 herc_qb herc_sx1 shieldState staticShape_p1 tank_p1 tank_p2 tank_p4 tank_ua1 tank_vj2 vehicle_m1 vehicle_m2 vehicle_m4 vehicle_m4.new vehicle_m5 vehicle_p0 vehicle_p1 vehicle_vm1 vehicle_x3 vehicle_x4 wb_complist_x3 flyer_rb4 flyer_vg1; do
 echo "## $f" >> $out
 timeout 600 ../.venv/bin/python -I ../scripts/port_file.py recon/program/code/$f.cpp 2>&1 | grep -v "^function" | awk '{print $1,$2,$3,$4,$5,$6,$7,$8}' | cut -c1-150 >> $out
done

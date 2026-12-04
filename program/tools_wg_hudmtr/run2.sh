#!/bin/bash
# usage: run.sh  -> compile work/wg_hudmtr/code/ar2.cpp and print strict/-S similarity of drawContacts
cd /home/olli/claude/transfer/linux_kit/starsiege; export SS_WORK=work/wg_hudmtr
.venv/bin/python -I scripts/try_func.py work/wg_hudmtr/code/ar2.cpp '@SimGui@HudMtrAimReticle@drawContacts$qqrp10GFXSurfacep9TS@C' 0x51ca50 2>&1 | head -2
.venv/bin/python -I scripts/funcdiff.py work/wg_hudmtr/tf/ar2.obj '@SimGui@HudMtrAimReticle@drawContacts$qqrp10GFXSurfacep9TS@Camera' 0x51ca50 -S > work/wg_hudmtr/d1.txt 2>&1; head -1 work/wg_hudmtr/d1.txt | cut -c120-

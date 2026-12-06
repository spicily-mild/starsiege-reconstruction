#!/bin/sh
# usage: fd.sh [funcdiff flags]  (rebuild p1 then funcdiff onRender)
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/shapevieww14 SS_SWAPS=work/shapevieww14/swaps.txt
.venv/bin/python scripts/port_file.py simGuiShapeView_w14_p1 2>&1 | grep -i "error\|FAILED"
.venv/bin/python scripts/funcdiff.py work/shapevieww14/simGuiShapeView_w14_p1.obj '@SimGui@GuiShapeView@onRender$qqrp10GFXSurface7Point2Irx5Box2I' 0x4ebd6c "$@" 2>&1

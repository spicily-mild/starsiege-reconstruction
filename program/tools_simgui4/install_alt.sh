#!/bin/sh
# waits until no check_state runs, then installs the private header (the guard hook blocks writes into recon/include during a check)
cd /home/olli/claude/transfer/linux_kit/starsiege
while pgrep -f "^/bin/sh tools/check_state" >/dev/null; do sleep 2; done
cp recon/program/tools_simgui4/simGui_p.h.alt.txt recon/include/simGui_p.h && echo installed

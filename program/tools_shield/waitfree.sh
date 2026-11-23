#!/bin/sh
cd /home/olli/claude/transfer/linux_kit/starsiege
while [ -e work/.check_state.lock ]; do sleep 3; done

#!/bin/sh
# joindel: one line per function, similarity from funcdiff -s (explicit retail addresses)
P=/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_joindel/pf.sh
$P pf joinDelegate >/dev/null 2>&1
for a in '@AddressBook@$bdtr$qqrv 0x53542c' '@AddressBook@readQuoted$qqrp8StreamIOpci 0x535478' '@SimGui@JoinDelegate@showList$qqr4booli 0x536214' '@SimGui@JoinDelegate@updateButtons$qqrv 0x536514' '@SimGui@JoinDelegate@pollMaster$qqrv 0x536758' '@SimGui@JoinDelegate@preRender$qqrv 0x536870' '@SimGui@JoinDelegate@pingAll$qqrv 0x536a44' '@SimGui@JoinDelegate@checkSelected$qqrv 0x536ad0' '@SimGui@JoinDelegate@joinSelected$qqrv 0x536ce8' '@SimGui@JoinDelegate@removeSelected$qqrv 0x536da0' '@SimGui@JoinDelegate@pickServer$qqrv 0x536eac' '@SimGui@JoinDelegate@onGameInfo$qqrp21ESCSDelegate@GameInfo 0x537104' '@SimGui@JoinDelegate@onNewContentControl$qqrp14SimGui@Controlt1 0x537194' '@SimGui@JoinDelegate@onMessage$qqrp9SimObjectul 0x537324' '@SimGui@JoinDelegate@saveConnectionType$qqrv 0x53780c' '@SimGui@JoinDelegate@setupAddDialog$qqrp14SimGui@Control 0x537900' '@SimGui@JoinDelegate@addFromDialog$qqrp14SimGui@Control 0x537aa4' '@SimGui@JoinDelegate@onDialogPop$qqrp14SimGui@Controll 0x537d04' '@SimGui@JoinDelegate@preRender$qqrv 0x536870'; do
  set -- $a
  r=$($P fd joindel/joinDelegate.obj "$1" $2 -s 2>&1 | head -1 | sed 's/^.*similarity//')
  echo "$2 $1 $r"
done

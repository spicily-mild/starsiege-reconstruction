#!/bin/bash
# usage: mk.sh NAME TITLE START END [START END ...]  : header of p4 (lines 1-131) + line ranges of esCSDelegate.cpp
D=recon/program/code
n=$1; t=$2; shift 2
{ sed -n 1,2p $D/esCSDelegate_p4.cpp | sed "1s/.*/\/\/ Reconstruction (retail 1.000), Starsiege-only, PART $n of esCSDelegate.cpp ($t; exact; 152nd we_escs). Names are GUESSES./"
  sed -n 3,131p $D/esCSDelegate_p4.cpp
  while [ $# -gt 0 ]; do sed -n "$1,$2p" ${SRC:-$D/esCSDelegate.cpp}; echo; shift 2; done
} > $D/$n.cpp

#!/usr/bin/env python3
"""waitdel helper: addfn.py FILE < snippet : insert the snippet before the last "};" (the closing of namespace SimGui) of FILE."""
import sys
p=sys.argv[1]; s=open(p).read(); add=sys.stdin.read().rstrip('\n')
k=s.rindex('\n};')
open(p,'w').write(s[:k]+'\n'+add+'\n'+s[k:])

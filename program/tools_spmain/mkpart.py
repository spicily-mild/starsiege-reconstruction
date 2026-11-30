#!/usr/bin/env python3
# usage: mkpart.py N ADDR1,ADDR2,... "comment"  -> recon/program/code/spMainDelegate_pN.cpp from spMainDelegate.cpp keeping only those functions (block starts "// 0xADDR")
import re, sys
n, addrs, note = sys.argv[1], sys.argv[2].split(','), sys.argv[3]
src = open('recon/program/code/spMainDelegate.cpp').read()
head, rest = src.split("namespace SimGui\n{\n", 1)
rest, tail = rest.rsplit("\n}", 1) if rest.rstrip().endswith("}") else (rest, "")
blocks = re.split(r'\n(?=// 0x)', rest)
pre = blocks[0]
keep = [b for b in blocks[1:] if re.match(r'// (0x[0-9a-f]+)', b).group(1) in addrs]
out = "// Reconstruction (retail 1.000, Starsiege-only; class run `spmain2` 2026-11-30), PART %s of spMainDelegate.cpp: %s\n" % (n, note) + head + "namespace SimGui\n{\n" + pre + "\n" + "\n".join(keep) + "\n}\n"
open('recon/program/code/spMainDelegate_p%s.cpp' % n, 'w').write(out)

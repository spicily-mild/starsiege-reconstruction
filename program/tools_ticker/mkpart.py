# usage: mkpart.py SRC DST "retail range text" ADDR[,ADDR...]  : cut the functions whose '// 0xADDR' comment starts a block
import re,sys
src,dst,rng,addrs=sys.argv[1:5]
s=open(src).read()
head,body=s.split("namespace SimGui\n{\n",1)
body=body.rsplit("};",1)[0]
blocks=re.split(r"(?m)^(?=// 0x[0-9a-f]+)",body)
keep=[b for b in blocks if any(b.startswith("// 0x"+a) for a in addrs.split(","))]
incl="".join(l+"\n" for l in head.splitlines() if l.startswith("#include"))
out="// Reconstruction (partial file of "+src.split('/')[-1]+"; ticker run 2026-11-26). Retail 1.000 "+rng+". Functions cut from the draft "+src.split('/')[-1]+" (evidence, bounds and names there and in tickerCtrl_p.h; all names GUESSES).\n"+incl+"\nnamespace SimGui\n{\n\n"+"".join(keep).rstrip()+"\n\n};\n"
open(dst,'w').write(out)

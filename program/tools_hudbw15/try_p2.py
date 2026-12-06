import sys,subprocess,re
# usage: try_p2.py "<helper body>" ; replaces the mapDelta body and the d.x/d.y scale lines, prints funcdiff similarity
base=open('recon/program/tools_hudbw15/p2_base.txt').read()
body=sys.argv[1].replace('\\n','\n')
s=re.sub(r"static inline Point2F mapDelta\(Point2F p, Point2F o\)\n\{.*?\n\}\n","static inline Point2F mapDelta(Point2F p, Point2F o)\n{\n"+body+"\n}\n",base,flags=re.S)
if len(sys.argv)>2: s=s.replace("            d.x = 0.125f * d.x;\n            d.y = 0.125f * d.y;\n",sys.argv[2].replace('\\n','\n')+"\n")
open('recon/program/code/simGuiHudBase_w15_p2.cpp','w').write(s)
subprocess.run(['.venv/bin/python','scripts/port_file.py','simGuiHudBase_w15_p2'],capture_output=True)
r=subprocess.run(['python3','scripts/funcdiff.py','work/hudbw15/simGuiHudBase_w15_p2.obj','@SimGui@HudMapView@renderLayer4$qqrp10GFXSurface7Point2I','0x510df4'],capture_output=True,text=True).stdout
print(r.splitlines()[0][-60:])

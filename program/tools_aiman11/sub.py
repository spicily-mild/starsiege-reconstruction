import sys,subprocess
# usage: sub.py OLDFILE NEWFILE  (replace text in p42, run t.sh; revert if worse unless KEEP)
f='recon/program/code/aiManeuver_p42.cpp'
s=open(f).read(); o=open(sys.argv[1]).read().rstrip('\n'); n=open(sys.argv[2]).read().rstrip('\n')
assert o in s,'old not found'
open(f,'w').write(s.replace(o,n,1))
print(subprocess.run(['recon/program/tools_aiman11/t.sh'],capture_output=True,text=True).stdout)
if len(sys.argv)>3 and sys.argv[3]=='revert': open(f,'w').write(s)

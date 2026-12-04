#!/usr/bin/env python3
"""usage: var.py NAME 'old=>new' ['old=>new'...]  : apply replacements (each must match) to the draft copy in work/pm_rest_b/code/PlayerManager.cpp, run try_func strict, print first line"""
import sys,subprocess,os,shutil
src=open('recon/program/code/PlayerManager.cpp').read()
for r in sys.argv[2:]:
    a,b=r.split('=>',1)
    a=a.replace('\\n','\n');b=b.replace('\\n','\n')
    if a not in src: print('NOMATCH',a);sys.exit(1)
    src=src.replace(a,b,1)
os.makedirs('work/pm_rest_b/code',exist_ok=True)
open('work/pm_rest_b/code/PlayerManager.cpp','w').write(src)
open('work/pm_rest_b/code/%s.txt'%sys.argv[1],'w').write(src)
o=subprocess.run(['python3','-I','scripts/try_func.py','work/pm_rest_b/code/PlayerManager.cpp',os.environ.get('SYM','processEvent'),os.environ.get('ADDR','0x41e00c')],capture_output=True,text=True).stdout
print(sys.argv[1],o.split('\n')[0],o.split('\n')[1][:90])

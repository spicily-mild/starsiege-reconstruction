# usage: tryv.py VARIANT.txt SYM ADDR : splice variant (starts with "// 0xADDR" comment, ends before next top-level comment) into a copy of hostDelegate.cpp, run try_func
import sys,subprocess,re
v=open(sys.argv[1]).read().rstrip()+"\n\n"
s=open('recon/program/code/hostDelegate.cpp').read()
tag=v.split('\n')[0].split(':')[0]
a=s.index(tag)
b=s.index('\n// 0x',a+5)+1
s=s[:a]+v+s[b:]
open('work/wd_host_a/code/hostDelegate.cpp','w').write(s)
r=subprocess.run(['.venv/bin/python','-I','scripts/try_func.py','work/wd_host_a/code/hostDelegate.cpp',sys.argv[2],sys.argv[3]]+sys.argv[4:],capture_output=True,text=True)
print('\n'.join((r.stdout+r.stderr).split('\n')[:int(30)]))

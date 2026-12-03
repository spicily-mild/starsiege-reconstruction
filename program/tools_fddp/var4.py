import subprocess
F='fddp/FearDynamicDataPlugin.cpp'
orig=open('fddp/base_f.cpp').read()
cur="const char **str = (const char **) ((char *) dat + cls->fieldTable[i].offset);"
V={'o':"const char **str = (const char **) (cls->fieldTable[i].offset + DWORD(dat));",
'p':"const char **str = (const char **) (cls->fieldTable[i].offset + (char *) dat);",
'q':"const char **str = (const char **) &((char *) dat)[cls->fieldTable[i].offset];",
'r':"DWORD off = cls->fieldTable[i].offset;\n            const char **str = (const char **) (off + DWORD(dat));"}
for k,n in V.items():
    open(F,'w').write(orig.replace(cur,n))
    r=subprocess.run(['../.venv/bin/python','-I','../scripts/try_func.py',F,'@DynamicDataPlugin@readObject$qqrr8StreamIOpxc','0x550f8c'],capture_output=True,text=True).stdout.split('\n')[0]
    print(k,r,flush=True)
open(F,'w').write(orig)

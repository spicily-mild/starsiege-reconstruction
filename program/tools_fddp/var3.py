import subprocess
F='fddp/FearDynamicDataPlugin.cpp'
orig=open(F).read()
S="(const char **) ((char *) dat + cls->fieldTable[i].offset)"
cur=f"            const char **str = {S};\n"
assert cur in orig
V={}
V['j']=(cur,"            const char **str = (const char **) ((char *) dat + cls->fieldTable[i].offset);\n            char *buf = 0;\n",None)
V['k']=(cur,f"            const char **str = {S};\n            str = str;\n",None)
V['l']=(cur,f"            const char **volatile_unused = 0;\n            const char **str = {S};\n",None)
V['m']=(cur,f"            const char *const *cstr = {S};\n            const char **str = (const char **) cstr;\n",None)
V['n']=(cur,f"            const char **str = {S};\n            if(!str)\n               break;\n",None)
for k,(o,n,_) in V.items():
    t=orig.replace(o,n)
    if k=='j': t=t.replace("            char *buf;\n","",1)
    open(F,'w').write(t)
    r=subprocess.run(['../.venv/bin/python','-I','../scripts/try_func.py',F,'@DynamicDataPlugin@readObject$qqrr8StreamIOpxc','0x550f8c'],capture_output=True,text=True).stdout.split('\n')[0]
    print(k,r,flush=True)
open(F,'w').write(orig)

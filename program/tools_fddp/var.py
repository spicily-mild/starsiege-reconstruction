import subprocess
F='fddp/FearDynamicDataPlugin.cpp'
orig=open(F).read()
a=orig.index("            int len;\n            sio.read(sizeof(int), &len);")
b=orig.index("            if(len)\n", a)
old=orig[a:b]
L="sio.read(sizeof(int), &len);"
S="(DWORD(dat) + cls->fieldTable[i].offset)"
V={}
V['a']=f"            const char **str = (const char **) {S};\n            char *buf;\n            int len;\n            {L}\n"
V['b']=f"            char *buf;\n            const char **str;\n            int len;\n            {L}\n            str = (const char **) {S};\n"
V['c']=f"            int len;\n            const char **str;\n            char *buf;\n            {L}\n            str = (const char **) {S};\n"
V['d']=f"            int len;\n            {L}\n            const char **str = (const char **) {S};\n            char *buf;\n"
V['e']=f"            int len;\n            {L}\n            char **str = (char **) {S};\n            char *buf;\n"
V['f']=f"            int len;\n            char *buf;\n            {L}\n            const char **str = (const char **) ((char *) dat + cls->fieldTable[i].offset);\n"
for k,v in V.items():
    open(F,'w').write(orig.replace(old,v))
    r=subprocess.run(['../.venv/bin/python','-I','../scripts/try_func.py',F,'@DynamicDataPlugin@readObject$qqrr8StreamIOpxc','0x550f8c'],capture_output=True,text=True).stdout.split('\n')[0]
    print(k,r,flush=True)
open(F,'w').write(orig)

import subprocess
F='fddp/FearDynamicDataPlugin.cpp'
orig=open(F).read()
a=orig.index("            int len;\n            char *buf;")
b=orig.index("         case TypeInt:",a)
S="(const char **) ((char *) dat + cls->fieldTable[i].offset)"
H=f"            int len;\n            sio.read(sizeof(int), &len);\n            const char **str = {S};\n"
V={}
V['g']=H+"""            if(len)
            {
               char *buf = new char[len];
               sio.read(len, buf);
               if(owned)
                  *str = buf;
               else
               {
                  *str = stringTable.insert(buf);
                  delete [] buf;
               }
            }
            else if(owned)
            {
               char *buf = new char[1];
               *str = buf;
               buf[0] = 0;
            }
            else
               *str = stringTable.insert("");
            break;
         }
"""
V['h']=H.replace("const char **str = ","const char **str; str = ")+"""            char *buf;
            if(len)
            {
               buf = new char[len];
               sio.read(len, buf);
               if(owned)
                  *str = buf;
               else
               {
                  *str = stringTable.insert(buf);
                  delete [] buf;
               }
            }
            else if(owned)
            {
               *str = buf = new char[1];
               buf[0] = 0;
            }
            else
               *str = stringTable.insert("");
            break;
         }
"""
V['i']=H+"""            if(len)
            {
               char *buf = new char[len];
               sio.read(len, buf);
               if(owned)
                  *str = buf;
               else
               {
                  *str = stringTable.insert(buf);
                  delete [] buf;
               }
            }
            else if(owned)
            {
               char *buf = new char[1];
               *str = buf;
               *buf = 0;
            }
            else
               *str = stringTable.insert("");
            break;
         }
""".replace("char *buf = new char[len];","char *buf;\n               buf = new char[len];")
for k,v in V.items():
    open(F,'w').write(orig[:a]+v+orig[b:])
    r=subprocess.run(['../.venv/bin/python','-I','../scripts/try_func.py',F,'@DynamicDataPlugin@readObject$qqrr8StreamIOpxc','0x550f8c'],capture_output=True,text=True).stdout.split('\n')[0]
    print(k,r,flush=True)
open(F,'w').write(orig)

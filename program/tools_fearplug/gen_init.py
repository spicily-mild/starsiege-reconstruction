# Generates the body of FearPlugin::init (retail 0x4aedd0) from the Ghidra export text of the function (run: python3 -I gen_init.py).
import re, subprocess, sys
txt = subprocess.run(['python3','-I','scripts/gfn.py','data/ghidra_export_retail','0x4aedd0'],capture_output=True,text=True).stdout
txt = re.sub(r'\n\s+;', ' ;', txt)
import struct
exe=open('data/builds/Starsiege_1000_retail.exe','rb').read()
pe=struct.unpack_from('<I',exe,0x3c)[0]
nsec=struct.unpack_from('<H',exe,pe+6)[0]; opt=struct.unpack_from('<H',exe,pe+20)[0]
secs=[]
for k in range(nsec):
    o=pe+24+opt+40*k
    vs,va,rs,ra=struct.unpack_from('<IIII',exe,o+8)
    secs.append((va+0x400000,vs,ra))
def cstr(addr):
    for va,vs,ra in secs:
        if va<=addr<va+vs:
            o=ra+addr-va; e=exe.index(b'\0',o); return exe[o:e].decode()
extra = {'DAT_006c9b81':'snow','DAT_006c9c24':'ban','DAT_006ca151':'Pick','DAT_006ca2df':'dist'}
out=[]
for m in re.finditer(r'CMDConsole__addCommand\s*\(\s*\*\(undefined4 \*\)\(param_1 \+ 8\),\s*(\w+|0x[0-9a-f]+),\s*&?(\w+),\s*(\d),\s*param_1\s*\)', txt):
    i, s, lvl = m.group(1), m.group(2), m.group(3)
    name = cstr(int(s[-6:],16))
    out.append((i,name,lvl))
for i,n,l in out:
    print('   Console->addCommand(%s, "%s", this%s);' % (int(i,0), n, ', 1' if l=='1' else ''))
print(len(out), file=sys.stderr)

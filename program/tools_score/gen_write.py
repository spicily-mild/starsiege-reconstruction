# makes a variants file for GuiScoreBoardController::write (try_variants format): python3 gen_write.py OUT
import sys
p='/home/olli/claude/transfer/linux_kit/starsiege/recon/program/code/guiScoreList.cpp'
s=open(p).read()
a=s.index("Persistent::Base::Error GuiScoreBoardController::write")
b=s.index("// 0x4ff634 (slot 0)")
old=s[a:b].rstrip('\n')
def fn(body):
    return 'Persistent::Base::Error GuiScoreBoardController::write( StreamIO &sio, int version, int user )\n{\n'+body+'   return Parent::write(sio, version, user);\n}'
v='@@ old\n'+old+'\n'
b1='   int zero = 0;\n'+''.join('   int d%d = zero;\n   sio.write(4, &d%d);\n'%(i,i) for i in range(10))
v+='@@ z1\n'+fn(b1)+'\n'
b2='   int zero = 0;\n'+''.join('   int d%d;\n   d%d = zero;\n   sio.write(4, &d%d);\n'%(i,i,i) for i in range(10))
v+='@@ z2\n'+fn(b2)+'\n'
open(sys.argv[1],'w').write(v)

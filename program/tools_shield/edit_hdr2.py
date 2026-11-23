p='recon/include/shieldState.h'
s=open(p).read()
a=s.index("// ShieldDefinition (RTTI, 204 B")
b=s.index("struct ShieldComponentPart")
new='''// The definitions (retail 1.000 allocates them in the three find-or-create functions 0x466bf8 / 0x466cf8 / 0x466e3c: new(0xc4) and
// new(0xb8) twice, an inline constructor that stores only the bytes +0x24 = 0 and +0xb0 = 1, no vtable store). The names are the
// 1.004 RTTI names (ShieldDefinition 204 B, ShieldModulatorDefinition 192 B, ShieldAmplifierDefinition 192 B, base
// MountableDefinition: 1.004 gained a vtable, +8 B each); the retail sizes 0xc4 / 0xb8 / 0xb8 are the 1.004 sizes minus 8.
struct MountableDefinition
{
   int id;                               // +0 (what the lists are searched by)
   char pad04[0x24 - 4];
   char f24;                             // +0x24 (the constructor stores 0)
   char pad25[0xb0 - 0x25];
   char fb0;                             // +0xb0 (the constructor stores 1)
   char padb1[0xb4 - 0xb1];
   MountableDefinition() { f24 = 0; fb0 = 1; }
};
struct ShieldDefinition : MountableDefinition      // 0xc4
{
   float f0b4;                           // +0xb4 capacity
   float f0b8;                           // +0xb8 (handed to the effect list add, 0x54ce24, as its last argument)
   float f0bc;                           // +0xbc recharge divisor
   float f0c0;                           // +0xc0 strength
};
struct ShieldModulatorDefinition : MountableDefinition { float f0b4; };   // 0xb8
struct ShieldAmplifierDefinition : MountableDefinition { float f0b4; };   // 0xb8
ShieldDefinition *findShieldDefinition(int id);                     // 0x466bf8 (finds by id or creates and appends)
ShieldModulatorDefinition *findShieldModulatorDefinition(int id);   // 0x466cf8
ShieldAmplifierDefinition *findShieldAmplifierDefinition(int id);   // 0x466e3c
'''
s=s[:a]+new+s[b:]
open(p,'w').write(s)
p='recon/program/code/shieldState.cpp'
s=open(p).read()
a=s.index("// the three lists the static initialiser")
b=s.index("// 0x465474\nShieldState::ShieldState()")
s=s[:a]+'''// the three lists the static initialiser at the end builds (0x71f434 / 0x71f444 / 0x71f454); filled by the find-or-create functions
VectorPtr<ShieldDefinition *> shieldDefinitions;                      // 0x71f434 (the dat plugin 0x4188d4 sets its fields)
VectorPtr<ShieldModulatorDefinition *> shieldModulatorDefinitions;    // 0x71f444
VectorPtr<ShieldAmplifierDefinition *> shieldAmplifierDefinitions;    // 0x71f454

'''+s[b:]
s=s.replace("         def = (ShieldDefinition *)shieldDefinitions[i];","         def = shieldDefinitions[i];")
s=s.replace("      def = (ShieldModulatorDefinition *)shieldModulatorDefinitions[i];","      def = shieldModulatorDefinitions[i];")
s=s.replace("      def = (ShieldAmplifierDefinition *)shieldAmplifierDefinitions[i];","      def = shieldAmplifierDefinitions[i];")
open(p,'w').write(s)

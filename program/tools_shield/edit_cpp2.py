p='recon/program/code/shieldState.cpp'
s=open(p).read()
a=s.index("// 0x466c84\nvoid ShieldModulatorState::initialise")
s=s[:a]+'''// 0x466bf8 (GUESS 0.3: the definition with this id; a new one, with the constructor's defaults, is appended when there is none)
ShieldDefinition *findShieldDefinition(int id)
{
   int i;
   for (i = 0; i < shieldDefinitions.size(); i++)
      if (id == shieldDefinitions[i]->id)
         return shieldDefinitions[i];
   ShieldDefinition *d = new ShieldDefinition;
   shieldDefinitions.push_back(d);
   return d;
}

// 0x466c84
void ShieldModulatorState::initialise(int id, ShieldComponentPart *p)
{
   def = 0;
   int i;
   for (i = 0; i < shieldModulatorDefinitions.size(); i++)
      if (id == shieldModulatorDefinitions[i]->id)
         break;
   if (i != shieldModulatorDefinitions.size())
   {
      def = shieldModulatorDefinitions[i];
      part = p;
      if (part && part->maximum > 0.0f)
         scale = 1.0f / part->maximum;
   }
}

// 0x466cf8
ShieldModulatorDefinition *findShieldModulatorDefinition(int id)
{
   int i;
   for (i = 0; i < shieldModulatorDefinitions.size(); i++)
      if (id == shieldModulatorDefinitions[i]->id)
         return shieldModulatorDefinitions[i];
   ShieldModulatorDefinition *d = new ShieldModulatorDefinition;
   shieldModulatorDefinitions.push_back(d);
   return d;
}

// 0x466d84 (GUESS 0.3: the strength factor of the amplifier, 1 without one)
float ShieldAmplifierState::factor()
{
   if (!def)
      return 1.0f;
   float v;
   if (part)
      v = part->current * scale;
   else
      v = 0.0f;
   return v * (def->f0b4 - 1.0f) + 1.0f;
}

// 0x466dc8
void ShieldAmplifierState::initialise(int id, ShieldComponentPart *p)
{
   def = 0;
   int i;
   for (i = 0; i < shieldAmplifierDefinitions.size(); i++)
      if (id == shieldAmplifierDefinitions[i]->id)
         break;
   if (i != shieldAmplifierDefinitions.size())
   {
      def = shieldAmplifierDefinitions[i];
      part = p;
      if (part && part->maximum > 0.0f)
         scale = 1.0f / part->maximum;
   }
}

// 0x466e3c
ShieldAmplifierDefinition *findShieldAmplifierDefinition(int id)
{
   int i;
   for (i = 0; i < shieldAmplifierDefinitions.size(); i++)
      if (id == shieldAmplifierDefinitions[i]->id)
         return shieldAmplifierDefinitions[i];
   ShieldAmplifierDefinition *d = new ShieldAmplifierDefinition;
   shieldAmplifierDefinitions.push_back(d);
   return d;
}
'''
open(p,'w').write(s)

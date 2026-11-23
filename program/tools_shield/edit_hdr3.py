p='recon/include/shieldState.h'
s=open(p).read()
s=s.replace("   ShieldModulatorState() { def = 0; part = 0; }\n","   ShieldModulatorState(ShieldModulatorDefinition *d = 0, ShieldComponentPart *p = 0) { def = d; part = p; }\n")
s=s.replace("   ShieldAmplifierState() { def = 0; part = 0; }\n","   ShieldAmplifierState(ShieldAmplifierDefinition *d = 0, ShieldComponentPart *p = 0) { def = d; part = p; }\n")
open(p,'w').write(s)

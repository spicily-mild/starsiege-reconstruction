p='recon/include/vehCust_w7_p.h'
s=open(p).read()
s=s.replace("   char pad2f4[4];\n   int slotIndex;","   char pad2e0[0x2f8 - 0x2e0];            // (GuiCellList is an empty stand-in here: its 0x14 B of members would sit at 0x2e0..0x2f4; the offsets below are retail's)\n   int slotIndex;")
open(p,'w').write(s)
s=open(p).read()
s=s.replace("   char pad2e0[0x2e0];","")
s=s.replace("   bool vehTab;                                        // +0x354","   virtual void onAction();                            // slot 52, 0x4f3334 (guiTabCtrl_p.h)\n   bool vehTab;                                        // +0x354",1) if "virtual void onAction();                            // slot 52, 0x4f3334" not in s else s
open(p,'w').write(s)

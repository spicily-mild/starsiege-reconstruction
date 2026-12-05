p='recon/include/vehCust_w7_p.h'
s=open(p).read()
s=s.replace("""   void setKeyText(const char *txt);                     // 0x4d7540
};""","""   void setKeyText(const char *txt);                     // 0x4d7540
   virtual void onAction();                              // slot 52, 0x4d7154 (guiButton_p.h)
   const char *textPtr() { return text; }                // SimpleText::text (+0x1d8, protected there; 0x4f10e0 passes its address)
};""")
s=s.replace("""   char pad2f4[0x320 - 0x2f4];
   SaveGame::Inventory *labInventory;""","""   char pad2f4[4];
   int slotIndex;                                        // +0x2f8 (GUESS 0.3: the mount slot being filled: 0..7 components, 8..13 weapons, 14 skins; 0x4f10e0 tests it)
   char pad2fc[0x320 - 0x2fc];
   SaveGame::Inventory *labInventory;""")
s=s.replace("""   SaveGame::Inventory *labInventory;                            // +0x320 (GUESS: the inventory the list may offer; 0 = all)""","""   SaveGame::Inventory *labInventory;                            // +0x320 (GUESS: the inventory the list may offer; 0 = all)
   bool campaignMode;                                    // +0x324 (GUESS 0.3: set by buildComponentList; 0x4f10e0 tests it with isCampaignGame)""",1)
s=s.replace("class GuiFireChainController : public GuiActiveArray { };   // RTTI 0x4c8f74, 8740 B","""class GuiFireChainController : public GuiActiveArray   // RTTI 0x4c8f74, 8740 B (guiFireChainController_p.h; members used here)
{
public:
   void setVehicle(SimObject *obj);      // 0x4fc5fc
   void applyGroups();                   // 0x4fc774
};""")
s=s.replace("   int   i1cc, i1d0;","   int   i1cc;                           // +0x1cc (the id of the component or weapon picked in the list)\n   char *skinName;                       // +0x1d0 (a new[] copy of the vehicle's skin name, 0x4f10e0; ctor sets 0)")
open(p,'w').write(s)

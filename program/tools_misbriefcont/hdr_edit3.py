p='recon/include/guiMisBriefController_p.h'
s=open(p).read()
a=s.index('struct BriefCampaign')
b=s.index('namespace SimGui')
s=s[:a]+'''struct BriefCampaign { char pad[0xfe78]; int date; };
struct BriefSave { char pad[0x190]; BriefCampaign *campaign; };   // the head of SaveGame (SaveGame.h: campaign at +0x190)
extern BriefSave gSaveGame;                          // 0x74c16c (SaveGame.h's gSaveGame; its .campaign is the pointer at 0x74c2fc)

'''+s[b:]
open(p,'w').write(s)
print('done')

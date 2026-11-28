p='recon/include/guiMisBriefController_p.h'
s=open(p).read()
s=s.replace('extern BriefCampaign *gBriefCampaign;                // 0x74c2fc','extern BriefCampaign *gCampaignInfo;                 // 0x74c2fc (the name actionCoordinator.cpp / recruitDelegate use)')
if 'class GuiBitmapCtrl' not in s:
    s=s.replace('class GuiTextWrap : public TextWrap','''class GuiBitmapCtrl : public BitmapCtrl              // RTTI 0x4be44c, 468 B; only its setBitmap(name) is called here (0x4be240, 136 B: BitmapCtrl::setBitmap, then a resource lock)
{
public:
   void setBitmap(const char *name);                 // 0x4be240
};
class GuiTextWrap : public TextWrap''',1)
open(p,'w').write(s)
print('done')

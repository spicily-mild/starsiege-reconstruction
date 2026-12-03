// Reconstruction (retail 1.000), PART x6 of joinDelegate.cpp (saveConnectionType 784 789). See joinDelegate.cpp.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "simBase.h"
#include "simGame.h"
#include "console.h"
#include "tVector.h"
#include "simTagDictionary.h"
#include "simGuiCanvas.h"
#include "simGuiCtrl.h"
#include "streamio.h"
#include "simGuiTextEdit.h"
#include "joinDelegate_p.h"

// ---- AddressBook ------------------------------------------------------------------------------------------------------------


extern bool gInJoinScreen;               // 0x713dd4 (BSS of another file; GUESS 0.2): set while the join screen is on
extern char versionString[];             // 0x6c3b9c (esCSDelegate.cpp)
extern void startShellMusic();           // 0x55ac00 (as in optionsDelegate.cpp; GUESS name)

namespace SimGui
{

// 0x53780c
void JoinDelegate::saveConnectionType()
{
   TextList_g *list = ((SimGui::GuiComboBox *) canvas->getContentControl()->findControlWithTag(0x230f1))->getArrayCtrl();
   Console->setVariable("$client::ConnectionType", list->getSelectedText());
}

}

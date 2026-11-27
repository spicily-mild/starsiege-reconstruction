// Reconstruction (partial file p1 of simGuiShapeView.cpp, retail 1.000 0x4ead94-0x4eb56f: onAdd, onRemove; _DATA = .dtb .dtf .sae (C38: the file's first literals, included from grdBlock.h grdFile.h simAction.h) and the literal "herc_pad.dts", 0x6d8a60-0x6d8a7b). The constructor 0x4eac30 (it emits the vtables, C30)
// is not in any part. Bounds of the whole 1999 file and the layout evidence: see simGuiShapeView.cpp and guiShapeView_p.h. Names are GUESSES (0.3-0.4).
#include "grdBlock.h"
#include "grdFile.h"
#include "simAction.h"
#include <string.h>
#include <math.h>
#include <dinput.h>
#include "simTagDictionary.h"
#include "guiShapeView_p.h"

namespace SimGui
{

// 0x4ead94 (slot 13). The camera, scene light and light are set up as in Tribes FearGui::SkinView::onAdd (and HudMtrDamage::onAdd, same inlined camera
// constructor); then the herc pad shape (a floor under the vehicle) is loaded and the marker bitmaps (tag 0x29826).
bool GuiShapeView::onAdd()
{
   if (!Parent::onAdd())
      return false;
   loadMarkerBitmaps(0x29826);
   camera = new TS::PerspectiveCamera(
      RectI(Point2I(0, 0), Point2I(640 - 1, 480 - 1)),
      RectF(Point2F(-320.0f, 240.0f), Point2F(320.0f, -240.0f)),
      256.0f, 1.0E8f);
   scene = new TS::SceneLighting;
   scene->setAmbientIntensity(ColorF(0.7f, 0.7f, 0.7f));
   light = new TS::Light;
   light->setType(TS::Light::LightDirectional);
   light->setIntensity(1.0f, 1.0f, 1.0f);
   scene->installLight(light);
   ResourceManager *rm = SimResource::get(manager);
   rsPad = rm->load("herc_pad.dts", true);
   if (bool(rsPad))
   {
      padInstance = new ESShapeInstance(rsPad, *rm);
      padInstance->updateDetail();
      padInstance->setPerspectiveScale(1.0f);
      padInstance->setDetailLevel(0);
   }
   lastTime = manager->getCurrentTime();
   if (shapeName[0])
      loadShape(shapeName);
   return true;
}

// 0x4eb4ac (slot 14)
void GuiShapeView::onRemove()
{
   delete camera;
   camera = 0;
   if (ownsInstance && instance)
      delete instance;
   instance = 0;
   if (padInstance)
      delete padInstance;
   padInstance = 0;
   delete scene;
   scene = 0;
   delete light;
   light = 0;
   Parent::onRemove();
}

};

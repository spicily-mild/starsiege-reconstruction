// Reconstruction (retail 1.000), Starsiege-only: part q4 of vehCustController.cpp (the whole-file draft holds the bounds and the evidence): retail 0x4f0184 calculateVehicleStats alone
// (1,696 B; the 1999 name vehicleLab__calculateVehicleStats is carried, unverified). Names are GUESSES (vehCustController_p.h). A part has no constructor, so it emits no vtable.
// The engine terms are inlined from the engine state at Vehicle +0x374 (as 0x4daa30 in guiVehicleSummaryCtrl_p.h: EngineTerm); views of EngineState, GUESS names 0.2.
#include "vehCustController_p.h"

struct LabEngine : EngineState
{
   float top()                      // none without a record, 0 (a double constant) without a status reference, else (health * scale + 1) * v4 / 2
   {
      if (rec == 0)
         return 0.0f;
      return def == 0 ? 0.0 : (def->health * scale + 1.0f) * v4 * 0.5f;
   }
};
template<class T> inline const T &labMin(const T &a, const T &b) { return a < b ? a : b; }
struct LabEngineRec { char pad00[0xbc]; float fbc; };
struct LabRecB4 { char pad00[0xb4]; float fb4; };
struct LabObj9c8 { LabRecB4 *rec; };   // what the +0x9c8 object of a vehicle holds first: a record with a float at +0xb4 (GUESS; own view)
struct LabVehView { char pad00[0x2c8]; Vehicle *veh; };    // GuiVehicleView +0x2c8 (guiVehIcon_p.h)

namespace SimGui
{

// 0x4f0184 (vehicleLab__calculateVehicleStats, carried name): fills the status displays of the vehicle lab from the vehicle being edited
void GuiVehCustController::calculateVehicleStats()
{
   m_fpuSetControlState(0xf7f);
   GuiStatusDisp *d;
   Vehicle *v = ((LabVehView *) dynamic_cast<GuiVehicleView *>(findControlWithTag(0x22557)))->veh;
   d = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x1fcc2));
   if (d)
   {
      d->setIntValue(0, v ? v->tech41c : 0);
      d->setIntValue(1, i1b0);
   }
   d = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x1fedb));
   if (d)
   {
      float a;
      if (v)
      {
         LabEngine *e = (LabEngine *) &v->obj374;
         float s = ((LabEngine *) &v->obj374)->top() > v->def->turn7c ? v->def->turn7c : ((LabEngine *) &v->obj374)->top();
         if (e->rec == 0)
            a = 0.0f;
         else
         {
            float m = (s > 0.0f ? s : -s) * e->v8;
            float k = 1.0f - m;
            float c = k + m * ((LabEngineRec *) e->rec)->fbc;
            a = (e->def->health * e->scale + 1.0f) * c * 0.5f * e->vc;
         }
      }
      else
         a = 0.0f;
      d->setValue(0, a);
      d->setValue(1, v ? v->def->f70 : 0.0f);
   }
   d = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x1fcc0));
   if (d)
   {
      d->setValue(0, v ? v->mass414 : 0.0f);
      if (v)
      {
         if (f1b8 > 0.1f)
         {
            float m = findVehicleDefinition(v->vehicleId)->massLimit5c;
            d->setValue(1, labMin(m, f1b8));
         }
         else
            d->setValue(1, findVehicleDefinition(v->vehicleId)->massLimit5c);
      }
      else
         d->setValue(1, 0.0f);
   }
   d = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x1fcc1));
   if (d)
   {
      d->setValue(0, v ? v->combat418 : 0.0f);
      d->setValue(1, f1b4);
   }
   d = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x1fd81));
   if (d)
   {
      float s0 = 0.0f, s1 = 0.0f;
      if (v)
      {
         LabEngine *e = (LabEngine *) &v->obj374;
         s0 = ((LabEngine *) &v->obj374)->top() > v->def->turn7c ? v->def->turn7c : ((LabEngine *) &v->obj374)->top();
         s1 = v->def->turn7c;
         s0 = 3.6f * s0;
         s1 = 3.6f * s1;
      }
      d->setValue(0, s0);
      d->setValue(1, s1);
   }
   d = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x1fd82));
   if (d)
   {
      d->setValue(0, v ? v->weaponMass() : 0.0f);
      d->setValue(1, v ? (((LabObj9c8 *) &v->obj9c8)->rec ? ((LabObj9c8 *) &v->obj9c8)->rec->fb4 : 0.0f) : 0.0f);
   }
   if (teamMode)
   {
      d = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x1fd40));
      if (d)
         d->setValue(0, (v ? v->mass414 : 0.0f) + f1c8);
      d = dynamic_cast<GuiStatusDisp *>(findControlWithTag(0x1fd3f));
      if (d)
         d->setValue(0, (v ? v->combat418 : 0.0f) + f1c4);
   }
   TextWrap *t = dynamic_cast<TextWrap *>(findControlWithTag(0x3abf8));
   if (t)
   {
      const char *msg = 0;
      if (v)
      {
         msg = v->limitError((float) i1b0, f1b8, f1b4);
         if (msg == 0)
            if (teamMode)
               msg = v->teamLimitError(f1c0, f1c8, f1bc, f1c4);
      }
      t->setText(msg ? msg : "");
   }
}

};

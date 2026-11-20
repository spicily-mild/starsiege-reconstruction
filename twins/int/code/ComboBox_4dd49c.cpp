// Reconstruction (partial file, twin integration). Retail 1.000 0x4dd49c-0x4dd4e9 (2 functions, 77 B, no _DATA).
// Code from recon/twins/job03.cpp (twin job03: ComboBox_g::onRemove and onDeleteNotify, verified SAME-SHAPE by
// scripts/twin_verify.py; the onDeleteNotify form is the one at 0x4dd4bc).
// Class, member and file names are GUESSES (confidence 0.3): the combo box and its pop-up control.
// The callees are real: SimManager::deleteObject, SimObject::clearNotify, SimSet::onDeleteNotify (swapped simBase.cpp) and
// SimGui::Control::onRemove (swapped simGuiCtrl.cpp), declared minimally with their real names.
// Minimal declarations only: the vptr is a 4-byte pad, no virtual function is declared or defined (no vtable).

struct SimObject;
struct SimManager { void deleteObject(SimObject *obj); };         // real
struct SimObject { void clearNotify(SimObject *obj); };           // real
struct SimSet { void onDeleteNotify(SimObject *obj); };           // real
namespace SimGui {
struct Control { void onRemove(); };                              // real
}

struct ComboBox_g
{
   char _vptr[4];
   char _pad0[0x40];                 // vptr (4) + 0x40 = 0x44
   SimManager *manager;              // +0x44
   char _pad1[0x2b8];                // 0x48..0x2ff
   SimObject *popUpCtrl;             // +0x300
   void onDeleteNotify(SimObject *object);   // 0x4dd4bc
   void onRemove();                          // 0x4dd49c
};

// 0x4dd49c
void ComboBox_g::onRemove()
{
   if (popUpCtrl != 0)
      manager->deleteObject(popUpCtrl);
   reinterpret_cast<SimGui::Control *>(this)->onRemove();
}

// 0x4dd4bc
void ComboBox_g::onDeleteNotify(SimObject *object)
{
   if (object == popUpCtrl)
   {
      reinterpret_cast<SimObject *>(this)->clearNotify(popUpCtrl);
      popUpCtrl = 0;
   }
   reinterpret_cast<SimSet *>(this)->onDeleteNotify(object);
}

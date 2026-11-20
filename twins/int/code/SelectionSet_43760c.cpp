// Reconstruction (partial file, twin integration). Retail 1.000 0x43760c-0x43762a (1 function, 31 B, no _DATA).
// Code from recon/twins/job06.cpp (twin job06: SelectionSet::onDeleteNotify, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3): the selection set drops the deleted object from its list.
// The callees are delinked (any name): ObjectList::removeStable and VehicleBase::onDeleteNotify. No virtual, no vtable.
class SimObject;

class ObjectList {
public:
   void removeStable(SimObject* obj);
};

class VehicleBase {
public:
   void onDeleteNotify(SimObject* obj);
};

class SelectionSet : public VehicleBase {
public:
   char _pad[0xce4 - 1 - 4];
   ObjectList objectList;
   void onDeleteNotify(SimObject* obj);
};

// 0x43760c
void SelectionSet::onDeleteNotify(SimObject* obj)
{
   objectList.removeStable(obj);
   VehicleBase::onDeleteNotify(obj);
}

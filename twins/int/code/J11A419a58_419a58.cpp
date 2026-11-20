// Reconstruction (partial file, twin integration). Retail 1.000 0x419a58-0x419a7f (1 function, 39 B, no _DATA).
// Code from recon/twins/job11.cpp (twin job11, 0x419a58 setNotifyObject, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3). The callees are real: SimObject::clearNotify(SimObject*)
// and SimObject::deleteNotify(SimObject*) (swapped simBase.cpp, 0x57f950 and 0x57f930), declared minimally with their real names.
// The notify object is at +0x68.

class SimObject;
class SimObject
{
public:
   void clearNotify(SimObject *o);    // real member, swapped simBase.cpp
   void deleteNotify(SimObject *o);   // real member, swapped simBase.cpp
};

struct J11A419a58
{
   char _p[0x68];
   SimObject *notifyObject;
   void setNotifyObject(SimObject *obj);
};

// 0x419a58
void J11A419a58::setNotifyObject(SimObject *obj)
{
   if (notifyObject)
      reinterpret_cast<SimObject *>(this)->clearNotify(notifyObject);
   notifyObject = obj;
   reinterpret_cast<SimObject *>(this)->deleteNotify(notifyObject);
}

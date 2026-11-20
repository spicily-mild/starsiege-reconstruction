// Reconstruction (partial file, twin integration). Retail 1.000 0x44fb18-0x44fb3b (2 functions, 38 B, no _DATA).
// Code from recon/twins/job06.cpp (twin job06: ShapeGroupRep::_addObject and _removeObject, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3). Retail order: _addObject (0x44fb18), _removeObject (0x44fb2c).
// The retail code passes the SimObject* argument on (edx is not touched) to SimShapeGroupRep::_addObject(SimObject*)
// (swapped simShapeGroupRep.cpp, 0x675f60), so the parameter is declared and forwarded; the twin's no-argument base call was wrong.
// No virtual function is defined here (no vtable). No string literals, no static data.
class SimObject;
class SimShapeGroupRep {
public:
   void _addObject(SimObject *io_pAdd);
};

class ShapeGroupRep : public SimShapeGroupRep {
public:
   void _addObject(SimObject *io_pAdd);
   void _removeObject(SimObject *io_pAdd);
   void resetUpdateRegions();
};

// 0x44fb18
void ShapeGroupRep::_addObject(SimObject *io_pAdd)
{
   SimShapeGroupRep::_addObject(io_pAdd);
   resetUpdateRegions();
}

// 0x44fb2c
void ShapeGroupRep::_removeObject(SimObject *io_pAdd)
{
   SimShapeGroupRep::_addObject(io_pAdd);
   resetUpdateRegions();
}

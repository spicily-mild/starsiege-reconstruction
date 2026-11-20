// Reconstruction (partial file, twin integration). Retail 1.000 0x48f368-0x48f385 (1 function, 30 B, no _DATA).
// Code from recon/twins/job11.cpp (twin job11: two-case processQuery, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3): the camera's query dispatch (waypoint or spline camera).
// The two handlers are delinked (any name). No base call, no virtual specifier, no vtable.
struct SimQuery_g { int type; };
class SimCameraWaypoint_g {
public:
   bool processQuery(SimQuery_g *query);
   bool onSimRenderQueryImage(SimQuery_g *query);
   bool onSimCollisionImageQuery(SimQuery_g *query);
};

// 0x48f368
bool SimCameraWaypoint_g::processQuery(SimQuery_g *query)
{
   switch (query->type)
   {
      case 0x400: return onSimRenderQueryImage(query);
      case 0x401: return onSimCollisionImageQuery(query);
      default: return false;
   }
}

// Reconstruction (partial file, twin integration). Retail 1.000 0x45c3a8-0x45c3cb (2 functions, 39 B, no _DATA).
// Code from recon/twins/left2.cpp (twin left2, DustManager processEvent/processQuery, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3). Retail order: processQuery (0x45c3a8), processEvent (0x45c3bc).
// No virtual function is defined here (no vtable). No string literals, no static data.
struct DEvent { int _vp; int type; };
struct DQuery { int type; };
class DustManager {
public:
   bool onFrame(const DEvent* e);
   bool onInput(DQuery* q);
   bool processEvent(const DEvent* event);
   bool processQuery(DQuery* query);
};
// 0x45c3a8
bool DustManager::processQuery(DQuery* query)
{
   switch (query->type) {
      case 0x402: return onInput(query);
   }
   return false;
}
// 0x45c3bc
bool DustManager::processEvent(const DEvent* event)
{
   switch (event->type) {
      case 0x40a: return onFrame(event);
   }
   return false;
}

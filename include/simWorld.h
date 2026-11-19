//----------------------------------------------------------------------------

//----------------------------------------------------------------------------

#ifndef _SIMWORLD_H_
#define _SIMWORLD_H_

#include "simBase.h"
#include "simEv.h"
#include "simAction.h"
#include "timer.h"

class GFXPalette;


//------------------------------------------------------------------------------
class SimWorld
{
protected:
   static GUID gameGuid;

   SimManager manager;
   Resource<GFXPalette> hPalette;
   bool renderEnabled;
   // reconstruction (retail 1.000): a double at +0x4118 (class 0x4120 B, SimGame allocates 0x4120 at 0x58dfb8): advanceToTime
   // (0x58c2f4) returns early when the new time equals it and stores it. Name a guess (0.4).
   double lastAdvanceTime;

	void setPalette(int transition);

public:
   SimWorld();
   virtual ~SimWorld();

	Resource<GFXPalette>& getPalette();
	bool setPalette(const char *paletteName, int transition=0);
	bool setPalette(Resource<GFXPalette> &hPalette, int transition=0);
   void delPalette();
   bool enableRender(bool);
   SimManager* getManager();

	virtual void advanceToTime(double time);
	virtual void render();
};   


inline Resource<GFXPalette>& SimWorld::getPalette()
{
   return ( hPalette );
}

inline bool SimWorld::enableRender(bool tf)
{
   return renderEnabled = tf;
}

inline SimManager* SimWorld::getManager()
{
   return ( &manager );
}

#endif


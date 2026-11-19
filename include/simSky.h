//--------------------------------------------------------------------------- 
//
// simSky.h
//
//--------------------------------------------------------------------------- 

#ifndef _TEXTUREDSKY_H_
#define _TEXTUREDSKY_H_

#include <simNetObject.h>
#include <simRenderGrp.h>
#include <ts_shapeInst.h>
#include <move.h>
#include <inspect.h>
#include <simContainer.h>

// by default the stars are in front of the sky c
#define PLANET_DISTANCE           19000.0f
#define TEXTUREDSKY_DISTANCE      20000.0f
#define STARFIELD_FRONT_DISTANCE  19500.0f
#define STARFIELD_BACK_DISTANCE   21500.0f

extern float STARFIELD_DISTANCE;
                             
#define BACKGROUND_SORTVALUE       0.0f
#define TEXTUREDSKY_SORTVALUE      10.0f
#define STARFIELD_FRONT_SORTVALUE  20.0f
#define PLANET_SORTVALUE           30.0f
#define STARFIELD_BACK_SORTVALUE   40.0f

//--------------------------------------------------------------------------- 


class SimSky : public SimContainer, SimRenderImage
{
   private:
      typedef SimContainer Parent;
      
   protected:
	   enum Constants {
	   	CurrentFileVersion = 2,	
	   };

      bool resolveColor;
      int skyIndex;
      int hazeIndex;
      ColorF skyColor;
      ColorF hazeColor;
      int paletteKey;

      enum NetMaskBits
      {
         Modified = 1,
      };
            
      bool    loaded;
      bool    initialized;   // reconstruction (retail 1.000): +0xd1, cleared by the ctor (0x57273b), set by initialize (0x5743b6),
                             // tested by render (0x57327e); name a guess (0.5). Sits in padding: the class size is unchanged.
		int     matListTag; 
      int     bottomColor;
      int     textures[16];
      float   featurePosition;
      Resource<TSMaterialList> hMaterialList;
      float size;
      float distance;

      void streamRead(StreamIO &sio);
      void streamWrite(StreamIO &sio);
      
      void load();
      void unload();   
      void calcPoints();
      bool initialize();      // reconstruction (retail 1.000, 0x57429c): returns bool (load tests al at 0x5728c7)
      bool onSimTimerEvent(); // reconstruction (retail 1.000): unreferenced member at 0x5743a0 that retries initialize(); name a guess (0.3)
      void makeBoundingBox();
      void setFillColor(GFXSurface *surface, int &index, ColorF &color);

      void renderSkyBand(TSRenderContext &rc);
      void renderSolid(TSRenderContext &rc);
      void set(ColorF color);

   public:
      static float PrefSkyDetail;
      // reconstruction (retail 1.000): 0x5743c0, (distance + size) * (SimTerrain::CurrentVisibleDistance * 1.2 / distance) * 2;
      // called by SimTerrain::getScopeDistance (0x56e18a). Name is a guess; the 1999 SimSky layout is not reconstructed.
      float getVisibleRadius();
		SimSky();
      ~SimSky();

      #pragma warn -hid
      void render(TSRenderContext &rc);
      #pragma warn +hid

      void set(int _matListTag, float _featurePosition, int _textures[16]);
      void setMaterialListTag(int _matListTag);

      bool processQuery(SimQuery*);
      bool processArguments(int argc, const char **argv);
		bool onAdd();
		void onRemove();
      void onPreLoad(SimPreLoadManager *splm);
		void inspectRead(Inspect *inspector);
		void inspectWrite(Inspect *inspector);

      DWORD packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream);
      void unpackUpdate(Net::GhostManager *gm, BitStream *stream);

	   DECLARE_PERSISTENT(SimSky);
      static void initPersistFields();
	   Persistent::Base::Error read(StreamIO &, int version, int user);
   	Persistent::Base::Error write(StreamIO &, int version, int user);
      int version();
};

//--------------------------------------------------------------------------- 

#endif

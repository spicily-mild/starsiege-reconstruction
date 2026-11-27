// Reconstruction (partial file p4 of simVolumetric2.cpp, retail 1.000): 0x65f858-0x65fce0 get_display_box .. bits_to_string. See simVolumetric2.cpp for the file bounds and the evidence.
// (drawSquare 0x65d5a0 first, the static array initialiser 0x660fd0-0x661025 last: three vector-new calls, ret at 0x661024). Evidence:
// the vtable users (BoxRenderDmlImage ctor 0x65f5d4 / SimVolumetric ctor 0x65f6e4), data 0x712b34..0x712c68 (octpts etc.), neighbours
// tedwindow (ends 0x65d5a0) and baseShadowRenderImage (starts 0x661100: 0x66102c.. is its data, not code). This run owns 0x65e204+.
// RUN RESULT: drawCube/inspectWrite/packUpdate/write are identical to retail under funcdiff -S (functional); inspectRead differs only in
// trailing float-constant bytes; all five lack retail's dead 0x74-byte frame block (see below). Parts simVolumetric2_pN.cpp (mkparts.py in
// recon/program/tools_volumetric) keep every line number of this file (AssertFatal uses __LINE__).
// Open (2026-11-18): drawCube 0x65e618, inspectWrite 0x65fce0, inspectRead 0x6600a0, packUpdate 0x6609a8 and
// write 0x660cd0 have the same instructions as retail but retail keeps a dead 0x74-byte block at the top of the
// frame ([ebp-0x74..ebp), never referenced; drawCube 'faces' is at ebp-0x76, write 'toggles' at ebp-0x78).
/* --------------------------------------------------------------------------- 

   simVolumetric.cpp  

----------------------------------------------------------------------------- */ 

//       COMMON\SIM\INC:
// #include "simLog.h"
// #include "commonEditor.strings.h"
#include "esfObjectTypes.h"

// #include <darkstar.strings.h>
// #include <editor.strings.h>
#include <commonEditor.strings.h>

//    simObjects\INC:
#include <MissionEditor.h>
#include <SimTerrain.h>

//    sim\Inc:
#include <simPersistTags.h>
#include <simMovement.h>
#include <d_caps.h>
#include "g_surfac.h"

#include "simVolumetric_p.h"
#include "simDamageEv.h"
#include "simResource.h"

// These will tell us when the container has been resized
   
/*-----------------------------------------------------------------------**
**                                                                       **
**               SimVolumetric::BoxRenderDmlImage                         **
**                                                                       **
**-----------------------------------------------------------------------*/

inline void SimVolumetric::BoxRenderDmlImage::
clipHaze(TS::TransformedVertex &tv, Point3F point)
{
   float rFactor; 

   tv.fDist = m_distf(point, cameraPos);

   if (tv.fDist > rVisibleDistance)
   {
      tv.fStatus |= TS::ClipFarSphere;
   }

   rFactor = (tv.fDist - rHazeDistance) * rHazeScale - 1.0;

   if (tv.fDist > rHazeDistance)
   {
      tv.fColor.haze = 1.0 - (rFactor * rFactor);
   }
   else
   {
      tv.fColor.haze = 0.0001f;
   }
}


























































































































































































































































































































































































































































































































































































Box3F SimVolumetric::get_display_box ( void )
{
   Point3F  pointMin = image.transform.p;
   Point3F  pointMax = image.dimensions;
   
   pointMax += pointMin;
   return Box3F ( pointMin, pointMax );
}


void SimVolumetric::set_bounding_box ()
{
   Box3F  box_in_world_space = get_display_box ();
   
   box_in_world_space.fMin -= image.boxExtra;
   box_in_world_space.fMax += image.boxExtra;
   
   setBoundingBox ( box_in_world_space );
}



void SimVolumetric::initTransform ( const Point3F * pos )
{
   EulerF      nulRot ( 0, 0, 0 );        // rotation is always zero.  
   Point3F     location;
   
   if ( pos == NULL )
      location.set ( 0, 0, 0 );
   else
      location = *pos;
      
   image.transform.set ( nulRot, location );
}


void SimVolumetric::syncBoxes()
{
   // set up collision image box.  is this only needed for mission editing?  
   set_bounding_box ();
}


// Set the file name and set mask bits if it's a name change.  Also return true if so.  
//
bool SimVolumetric::setFileName ( const char *fileName )
{
   delete [] dmlFileName;
   dmlFileName = NULL;

   setMaskBits ( Edited );

   if ( fileName != NULL && fileName[0] )
   {
      dmlFileName = new char[strlen(fileName) + 1];
      strcpy ( dmlFileName, fileName );
      return true;
   }

   return false;
}



// only do on ghost?  
void SimVolumetric::loadDml ( void )
{ 
   image.texturesOff ();
    
   if ( dmlFileName != NULL )
   {
      ResourceManager *rm = SimResource::get(manager);

      matList = rm->load ( dmlFileName, true );       // loads just names

      if ( bool(matList) )
      {
         matList->load ( *rm, true );            // this loads contents 
         if ( matList->isLoaded() )
         {
            image.setDml ( matList );
            image.texturesOn ();                // set to off normally. 
         }
      }
   }
   
   if ( ! image.texturing () )
      image.setDml ( NULL );
}




/*--------------------------------------------------------------------------*
**                                                                         **
**                   Handle the inspector read and write.                  **
**                     Mission editing handling...                         **
**                                                                         **
**-------------------------------------------------------------------------*/

   
bool SimVolumetric::enable_editing ()
{
   if ( mode == PLAYING )
   {
      mode = EDITING;
      
      // WANT TO TURN ON THOSE FACES WHICH ARE INVISIBLE AND PUT 
      // A LOUD COLOR ON THEM.  ??
      
      // image.texturesOff ();
      return ( true );
   }
   return ( false );
}

   
bool SimVolumetric::enable_playing ()
{
   if ( mode == EDITING )
   {
      mode = PLAYING;
      // image.texturesOn ();
      return ( true );
   }
   return ( false );
}


const char * SimVolumetric::fetchTagString ( Int32 Id ) 
{
   return ( SimTagDictionary::getString(manager, Id) );
}


// vol_type_filter (static IString, 0x712b74, unreferenced) is left out of the part: nothing references it, the relink would drop its data


// These flags must be in order of the bits in flag array.  
//    Figure out from string which bits are wanted.  Used to toggle
//       faces.
//
UInt16 SimVolumetric::string_to_bits ( const char * str )
{
   UInt16         bits = 0;
   const char     *on = fetchTagString ( IDITG_SV_TOGGLE_PARSE_UPPER );
   Int16          len = strlen ( on );

   for ( Int16 i = 0; i < len; i++ )
      if ( strchr ( str, on [ i ] ) != NULL )
         bits |= BIT(i);

   return ( bits );
}

// Modify a string on the bits selected.  For each OFF flag - convert that 
// letter to lower case.  A lowercase array is used to avoid tolower() 
// for the sake of globalization.
//
char * SimVolumetric::bits_to_string ( char modify [], UInt16 bits )
{
   const char     *on = fetchTagString ( IDITG_SV_TOGGLE_PARSE_UPPER );
   const char     *off = fetchTagString ( IDITG_SV_TOGGLE_PARSE_LOWER );
   Int16          len = strlen ( on );
   char           *cp;
                       
   for ( Int16 i = 0; i < len; i++ )
      if ( ! ( bits & BIT(i) ) )
         if ( (cp = strchr ( modify, on[i] )) != NULL )
            *cp = off [ i ];

   return ( modify );
}




























































































































































































































































































































































































































































































































































































































































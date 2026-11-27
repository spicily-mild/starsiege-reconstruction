// Reconstruction (partial file p5 of simVolumetric2.cpp, retail 1.000): 0x6603d8-0x6609a8 query/event handlers .. updateObject. See simVolumetric2.cpp for the file bounds and the evidence.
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
















































































































































































































































































































































































































































































































































































































































































































































































































































































bool SimVolumetric::onSimCollisionImageQuery(SimCollisionImageQuery* /*query*/)
{
   // query->count = 1;
   // query->image[0] = &collisionImage;
   // collisionImage.transform = getTransform();

   return false;
}


bool SimVolumetric::onSimObjectTransformQuery(SimObjectTransformQuery *query)
{
   query->tmat = fetchTransform();
   
   return true;
}


bool SimVolumetric::onSimRenderQueryImage(SimRenderQueryImage* query)
{
   // Figure out which bitmap here and set that.  

   if ( image.texturing () )
   { 
      int   numBitmaps;
      if ( bool ( numBitmaps = matList->getMaterialsCount () ) )
      {
         // I know there's a better way here:
         float   tval = (manager->getCurrentTime() * animTimeScale);
         long    round_down = (long)tval;
         tval -= round_down;
         tval *= numBitmaps;
         round_down = (long)tval % numBitmaps;
         image.setBmpIndex ( (Int16) round_down );
      }
   }
   
   // Need to set itype, and sort key.  

   query->count = 1;
   query->image[0] = &image;

   return true;
}


bool SimVolumetric::onSimImageTransformQuery ( SimImageTransformQuery* query )
{
   query->transform = fetchTransform();
   return true;
}


bool SimVolumetric::onSimObjectTransformEvent ( const SimObjectTransformEvent * event )
{
   setMaskBits ( Moved );
   
   image.transform = event->tmat;
   return true;   
}

bool SimVolumetric::onAdd()
{
    if ( ! Parent::onAdd() ) 
        return false; 

   image.manager = manager;

   AssertFatal ( manager, "SimVolumetric::onAdd no manager" );
    
   // add to root container, 
   SimContainer *root = NULL;
   
   root = findObject(manager, SimRootContainerId, root);
   AssertFatal ( root, "SimVolumetric::onAdd: no root container" );

   // if ( isGhost () )
      //  ;
       // containerMask = SimCameraObjectType;
   // else 
      containerMask = ~ ( SimMarkerObjectType     |   SimTerrainObjectType    |
                           SimDefaultObjectType    |   SimInteriorObjectType   |
                           SimMissionObjectType    |   SimShapeObjectType      |
                           SimContainerObjectType  |   SimCameraObjectType );

   //      containerMask = -1;
   // FearPlayerObjectType for debugging.
   //      containerMask = (1 << 30);       

   root->addObject ( this );

   loadDml ();
  
   syncBoxes ();
 
   setMaskBits ( Edited | Moved );
    
   return true;
}


bool SimVolumetric::onSimEditEvent(const SimEditEvent *event)
{
   // See simObjects\code\MissionEditor.cpp for posting of event.  
   if( event->editorId == SimMissionEditorId )
   {
      if( event->state )      // if mission editor being turned on
      {
         if ( mode != EDITING )
            enable_editing();
      }
      else         // editing going offline.
      {
         if ( mode == EDITING )
            enable_playing ();
     }
     return true;
  }
         
  return false;
}


#define  InsureForceApply        (1 << 7)
#define  GetPctMask              (InsureForceApply-1)
#define  OneHundredPct           GetPctMask
#define  TimeBetweenWakeups      0.50


#if   0           // OLD_TIMER_CODE
void SimVolumetric::setWakeUp ( float timeHence )
{
   SimTimerEvent::post( this, (float)manager->getCurrentTime() + timeHence );
}

bool SimVolumetric::addObject ( SimContainer * obj )
{
   if ( ! flags.test(Awake) )
   {
      flags.set ( Awake );
      setWakeUp ( 0.0 );
   }
   return ( Parent::addObject ( obj ) );
}


// Find all intersecting objects, if any, and send them messages about drag
//  and such.  If there are no objects inside, then we go back to sleep.
//
bool SimVolumetric::onSimTimerEvent ( const SimTimerEvent * /*event*/ )
{
   if ( damagePerSec  &&  !objectList.empty () )
   {
      SimContainerList::iterator     itr;
      for ( itr = objectList.begin(); itr != objectList.end(); itr++ )
      {
         SimContainer    *obj = *itr;
         int               iPct = ( obj->getContainerData() & GetPctMask );
         
         if ( iPct )
         {
            SimMovement       * mvObj = dynamic_cast<SimMovement *> (obj);

            if ( mvObj != NULL )
            {
               SimDamageEvent    dmgEvent;
               
               dmgEvent.damageValue = damagePerSec * TimeBetweenWakeups;
               dmgEvent.damageValue *= (float)iPct;
               dmgEvent.damageValue /= (float)OneHundredPct;

               dmgEvent.damageType    = 0;
               dmgEvent.collisionInfo = NULL;
               dmgEvent.origin        = getId();
               dmgEvent.mv.set(0, 0, 0);
               
               mvObj->processEvent ( &dmgEvent );
            }
         }
      }
      setWakeUp ( TimeBetweenWakeups );
   }
   else
      flags.clear ( Awake );

   return true;
}
#endif

bool SimVolumetric::processQuery(SimQuery *query)
{
   switch (query->type) {
      onQuery(SimRenderQueryImage);
      onQuery(SimCollisionImageQuery);
      onQuery(SimObjectTransformQuery);
   }
   return false;
}

bool SimVolumetric::processEvent(const SimEvent *event)
{
   switch (event->type) {
      onEvent(SimObjectTransformEvent);
      // onEvent(SimTimerEvent);
      onEvent(SimEditEvent);
   }
   return false;
}


// Apply our influences for the object and leave a computed percentage in
//    the object's containerData field.  
// 
void SimVolumetric::applyInfluence ( SimMovement * mobj )
{
   float       fPercent = 1.0;
   int         newPct, oldPct = (mobj->getContainerData() & GetPctMask);
   Box3F       checkBox  = get_display_box ();
   Box3F       mobjBox = mobj->getBoundingBox ();
   bool        min_inside = checkBox.contains ( mobjBox.fMin );
   bool        max_inside = checkBox.contains ( mobjBox.fMax );
   
   if ( min_inside && max_inside )
   {
      newPct = OneHundredPct;
   }
   else if ( ! min_inside && ! max_inside )
   {
      newPct = 0;
      fPercent = 0.0;
   }
   else     // figure out percentage overlap.  rely on knowing that min or max 
   {        // is inside to keep the math down.  

      #define  CHECK_AXIS(v,a)                                                \
      {                                                                       \
         if ( mobjBox.fMin.a < checkBox.fMin.a )                              \
            v *= ((mobjBox.fMax.a - checkBox.fMin.a) / mobjBox.len_##a() );   \
         else if ( mobjBox.fMax.a > checkBox.fMax.a )                         \
            v *= ((checkBox.fMax.a - mobjBox.fMin.a) / mobjBox.len_##a() );   \
      }

      CHECK_AXIS ( fPercent, x );
      CHECK_AXIS ( fPercent, y );
      CHECK_AXIS ( fPercent, z );

      newPct = fPercent * OneHundredPct;
      AssertFatal ( newPct >= 0 && newPct <= OneHundredPct, "SimVolumetric:bad math" );
   }

   if ( newPct != oldPct || (mobj->getContainerData() & InsureForceApply) )
   {
      // we're guaranteed that the pct will be set the first time since below
      // it sets the insure flag when we enter.  
      mobj->setContainerData ( newPct );

      mobj->setContainerDrag ( containerDrag * fPercent );
      mobj->setContainerCurrent(currentVelocity * fPercent, currentDrag * fPercent);

      // Buoyancy
      if (density != 0.0f) { 
         Point3F  vec;
         if (mobj->getForce(SimMovementGravityForce,&vec)) {
            // Density * volume * gravity
	         float scaledDensity = density * fPercent;
            vec *= -scaledDensity / mobj->getDensity();
            mobj->addForce(SimMovementBuoyancyForce,vec,true);
         }
      }
   }
}


// Container database virtuals
void SimVolumetric::enterContainer(SimContainer* obj)
{
	Parent::enterContainer(obj);
   if (SimMovement* mobj = dynamic_cast<SimMovement*>(obj)) 
   {
      mobj->setContainerData ( InsureForceApply );
      applyInfluence ( mobj );
   }
}

void SimVolumetric::leaveContainer(SimContainer* obj)
{
   if (SimMovement* mobj = dynamic_cast<SimMovement*>(obj))
      mobj->removeForce(SimMovementBuoyancyForce);
	Parent::leaveContainer(obj);
}

bool SimVolumetric::updateObject ( SimContainer* obj )
{
   if (SimMovement* mobj = dynamic_cast<SimMovement*>(obj))
      applyInfluence ( mobj );


   return Parent::updateObject ( obj );
}



/*-------------------------------------------------------------------------**
**                                                                         **
**               Handle the pack and unpack updates to                     **
**                 refresh the ghosts                                      **
**                                                                         **
**-------------------------------------------------------------------------*/































































































































































































































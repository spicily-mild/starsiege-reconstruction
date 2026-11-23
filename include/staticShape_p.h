// Reconstruction (private header of staticShape_p1*.cpp; nothing else includes it). Not a 1999 header: where the 1999 source declared
// StaticShape is unknown. Every name is a GUESS (confidence 0.2-0.4 unless a string or a script names it).
//
// Layout evidence: retail RTTI StaticShape 1,896 B (0x768), base SimTSShape 820 B (0x334; the Tribes SimTSShape of simTSShape.h has the
// same size, so the base comes from the Tribes header and its members m_currNumAnimations/m_playingAnimations/m_resShape/m_resHulk/
// m_animParams are the ones the retail code uses at 0x29c/0x29d/0x2a8/0x2ac/0x2b0). Own members 0x334-0x768, from the constructor
// 0x44ff7c and the functions 0x450344-0x4526e4:
//   0x334 bool       resolveFns   set by onAdd, cleared by fnResolve (0x4506d0: the script function names are looked up again)
//   0x338 int        lastDamager  object id of the last damage event's origin (events type 0/1 only, 0x451604)
//   0x33c char[8]    idString     passed to the script functions as the first argument (&field, not a pointer: callFn takes its address)
//   0x344 const char *className   the class name tried second by fnLookup (twin 0x4782a4, 0x45792c: same code in two other classes)
//   0x348..0x35c  char *fn[6]     structure::onAdd/onAttacked/onEnabled/onDisabled/onDestroyed/onScan names found by fnResolve
//   0x360..0x363  bool           0x360 team/targetable id byte given to queries; 0x361 and 0x362 gate queries 0x493/0x494; 0x363 unused
//   0x364 SSRenderImage          0x230 B: ShadowRenderImage + SimShapeImageDet + owner at +0x228 (0x58c); itype (+4 = 0x368) is set from
//                                the flag at 0x606, transform (+0x58 = 0x3bc) copied from the object's transform, shape (+0x90 = 0x3f4)
//   0x594 SimCollisionTS3Image   0x68 B (collisionLevel 0x5d8, shapeInst 0x5dc, bbox 0x5e0, collisionDetail 0x5f8): the sizes agree with Tribes
//   0x5fc TS::ShapeInstance *shapeInst, 0x600 TS::PartInstance *hulkInst (the destroyed form)
//   0x604 bool facesAlive, 0x605 bool facesDestroyed (collisionLevel CollideFaces when set), 0x606 bool translucent, 0x607 bool (unused here)
//   0x608 bool (ctor zero), 0x60c AnimSlot anim[8] (12 B each: thread, start time, autoStart byte), 0x66c .. scalars (see below)
// The scalars 0x66c-0x758 are named where a function uses them; the rest are padding at their real offsets.
//   0x66c float 1000.0, 0x670 bool, 0x671 bool smokeOn (0x451aa8), 0x674 float 1000.0 (damage threshold: onAdd/acceptForwardedDamage),
//   0x678 float 100.0 (damage the self-destruct event carries), 0x67c bool, 0x67d bool hasHulk, 0x67e bool exploding (idempotence guard of
//   0x452428), 0x67f bool destroyedNotified (guard of spawnExplosion 0x451aa8), 0x680 float (delay of 0x4526e4), 0x684/0x688/0x68c int
//   effect ids (sound/explosion of the destroyed state), 0x6c0/0x6c4/0x6c8 int explosion ids with their positions (3 floats each at
//   0x6cc/0x6d8/0x6e4) and times (0x6f0/0x6f4/0x6f8 ints, 60) and delays (0x6fc, 0x700), 0x704/0x708/0x70c SimObject * the spawned
//   explosions (cleared by onDeleteNotify), 0x710 float 500.0, 0x720 float 60.0, 0x724 float 0.25, 0x72c float 0.3,
//   0x734/0x738 char * define names (resolved by onAdd into 0x73c/0x740), 0x744 int, 0x748 int node index, 0x74c Point3F offset,
//   0x758 Vector<TargetEntry> (0x10 B: count, size, block/flags, array at +0xc = 0x764; entries of 8 B: object id, value at obj+0x314).
#ifndef _STATICSHAPE_P_H_
#define _STATICSHAPE_P_H_
#include "simBase.h"
#include "simMovement.h"
#include "simGame.h"
#include "tVector.h"
#include "inspect.h"
#include "simEv.h"
#include "simDamageEv.h"
#include "simFire.h"
#include "simShapeGroupRep.h"
#include "simTSShape.h"
#include "simCollisionImages.h"
#include "shadowRenderImage.h"
#include "ts_shapeInst.h"
#include "ts_partInstance.h"
#include "simResource.h"
#include "simPlanet.h"      // SimPlanet::shadows (0x716e51) and SimPlanet::shadowDirection (0x716e54), used by the render query (staticShape_p2.cpp)
#include <resManager.h>
#include "simRenderGrp.h"
#include "simCollision.h"
#include <m_mat3.h>

class StaticShape;
extern int teamIndex(BYTE team);                        // 0x4194c4 (as PlayerManager.cpp: 1, 2, 4, 8 -> 0..3, else -1; GUESS 0.4)
extern unsigned char teamMask[4];                       // 0x71e074 (GUESS 0.2: per team index a bit mask of the teams it is allied with / sees)
extern char sub_419748(Inspect *insp);                  // 0x419748 (inspector: reads the team selection; another file; GUESS 0.4)
extern void sub_4196e4(Inspect *insp, int team);       // 0x4196e4 (inspector: writes the team selection; GUESS 0.4)

// Inspect description ids (1999 script names, data/extract/pick_nov13/data1_files/scripts/Itag.Strings.cs, commonEditor.strings.cs; pick_dec11 for the shadow ones)
enum SSInspectIds
{
   IDITG_SHORTNAME = 400044, IDITG_LONGNAME = 400045, IDITG_TEAM = 400057, IDITG_SENSORABLE = 400058, IDITG_TARGETABLE = 400025,
   IDITG_SHAPECOLLFACES = 400039, IDITG_HULKCOLLFACES = 400040, IDITG_ISSHAPETRANSPARENT = 400041, IDITG_DISABLECOLLISIONS = 400042,
   IDITG_TARGETPRIORITY = 400043, IDITG_DODEBRIS = 400090, IDITG_EXPLODEIMPULSE = 400091, IDITG_DEBRISTIMEOUT = 400092,
   IDITG_DEBRISFALLTHRU = 400093, IDITG_FIRETAG = 400094, IDITG_FIREOFFSET = 400095, IDITG_FIREDURATION = 400096,
   IDITG_FIREDAMAGETHRESH = 400097, IDITG_FIREDAMAGERATE = 400098, IDITG_FIRENOANIM = 400099, IDITG_IMPULSEOFFSET = 400100,
   IDITG_DEBRIS_EXP_PROB = 400101, IDITG_DEBRIS_ELASTIC = 400102, IDITG_DEBRIS_SINK = 400103, IDITG_EXPOFFSET = 400104,
   IDITG_EXPTIME = 400105, IDITG_FIRETIME = 400106, IDITG_HULKFROM = 400107, IDITG_BLAST = 400108, IDITG_DRAWSHADOW = 400143,
   IDITG_SHADOWPERIOD = 400144, IDCOMEDIT_ITG_CLASSNAME = 1010001, IDITG_VISIBLE = 1100011, IDITG_SSP_EXPLOSIONTAG = 1010108
};

// small local stand-ins for events and queries whose 1999 classes are unknown (every name and member a GUESS 0.2; offsets from retail)
struct TargetObj : SimObject { char pad[0x314 - sizeof(SimObject)]; int targetValue; };   // what event 0x452 carries: id at +0x3c, a value at +0x314
struct TargetEvent : SimEvent { char added; char pad21[3]; TargetObj *object; };           // event 0x452 ("Targeteur" changed): +0x20 added flag, +0x24 object
struct ScanEvent : SimEvent { SimObject *scanner; };                                       // event 0x469: +0x20 the scanning object
struct Event420 : SimEvent { int kind; float value; };                                      // event 0x420: +0x20 kind (3 = ?), +0x24 a value
struct Query493 : SimQuery { unsigned typeMask; char id; char pad9[3]; float f; int g10; int g14; int g18; };   // query 0x493 (+4 type mask, +8 id byte, +0xc 2.0, +0x18 0)
struct Query494 : SimQuery { unsigned typeMask; char id; char pad9[3]; int pad0c; int val; char *name; void *shape; int g1c; };   // query 0x494
struct Query495 : SimQuery { TMat3F xform; Point3F p1; Point3F p2; Point3F offset; };                  // query 0x495: the transform and the node offset
struct ResHolder { char pad[0x60]; ResourceManager *rm; };                                   // what the manager returns for id 2 (as in herc_p.h)
int ssNodeIndex(const TS::Shape *shape, int node);
// the damage parent's class in retail: the ShapeGroupRep file (twin recon/twins/int/code/ShapeGroupRep_44fb18.cpp) names 0x44fabc resetUpdateRegions (GUESS 0.3)
class ShapeGroupRep : public SimShapeGroupRep { public: void resetUpdateRegions(); };
struct Reporter { void report(SimManager *m, int victimId, SimObject *o); };          // 0x55302c (GUESS 0.2: reports a kill to the HUD/score object at 0x74c13c)
extern Reporter reporter;                                                              // 0x74c13c (GUESS 0.2)
extern bool hudExtra;                                                                  // 0x74d85c (the flag tank_p1.cpp calls hudExtra)
extern bool ssAimMode;                                                                 // 0x6c7d70 (GUESS 0.2: a byte flag that routes the shape instance through the AimObj helpers)
extern float ssShadowScale;                                                            // 0x6ba200 (data of this file; GUESS 0.3: the shadow detail scale, 0 = no shadow)
extern float ssAimTime;                                                                // 0x6ba204 (data of this file; GUESS 0.2)
extern float ssPerspective;                                                            // 0x6ba208 (data of this file; the perspective scale of the render, GUESS 0.3)
extern SimContainer *findObject(SimManager *m, SimObjectId id, SimContainer *);                // 0x407854 (as herc_p2.cpp: a container of the manager by id)
extern int ssDamageTable;                                                              // 0x6b9cc0 (GUESS 0.2)
void ssRadiusDamage(const Point3F *pos, const Point3F &dir, int table, float r2, float r1, SimDamageEvent *ev, int src, SimManager *m);   // 0x44bec8 (GUESS 0.2; names guessed: Borland __fastcall pushes the stack parameters left to right, so the retail pushes (radius*1.5, 1000.0, event, -1, manager) give this order)

// the pair the Vector at 0x758 holds (GUESS 0.3): an object id and a value read from that object at +0x314
struct TargetEntry
{
   int id;
   int value;
};

// StaticShape::SSRenderImage (retail type name; names of its members are GUESSES). 0x230 B at StaticShape +0x364.
class SSRenderImage : public ShadowRenderImage, public SimShapeImageDet
{
public:
   StaticShape *owner;                     // +0x228 (set by 0x450448; ShadowRenderImage is 0x224 B, SimShapeImageDet 4 B)
   float       lightScale;                 // +0x22c (size 0x230 from retail RTTI; render() multiplies the scene's ambient and first light by it; GUESS name 0.4)
   void resetShadow() { nextShadowUpdateTime = -1.0f; shadowSettings.recacheProjection = true; }   // GUESS name (0x3b4 = +0x50 float -1.0, 0x395 = +0x31 = shadowSettings.recacheProjection)
   SSRenderImage();                        // 0x454200
   ~SSRenderImage();
   ShapeImageType getImageType() const;
   void setShadowDetails(TS::RenderContext &rc);   // 0x454240 (virtual of BaseShadowRenderImage)
   void render(TS::RenderContext &rc);             // 0x454274
};

// retail writes the time scale of a TS::ShapeInstance::Thread directly (+0x18); the Tribes class keeps it private behind setTimeScale (a call): this view
// stands in until the shared header lets us (REQUEST to headers: make Thread::fTimeScale reachable, or setTimeScale inline). GUESS (0.4).
struct ThreadView { char pad[0x18]; float timeScale; void setTimeScale(float scale) { timeScale = scale; } };

// one of the eight animation slots (0x60c + 12 * i; GUESS 0.4: a thread of the shape instance, its start time, the autoStart flag)
struct AnimSlot
{
   TS::ShapeInstance::Thread *thread;      // +0
   float                      startTime;   // +4 (-1.0 when unused)
   char                       autoStart;   // +8 (as SimTSShape::AnimationParams.autoStart)
};

// the shape instance StaticShape creates (0x4bbf94 constructs it: a Starsiege-only class derived from TS::ShapeInstance; its size 0x1bc is the allocation
// size in 0x45104c, and the material list sits at +0x168: 0x450448/0x45082c use +0x170 (fOffset), +0x184 (the array) and +0x194 (fRGBMapped) of it).
// GUESS name and members (0.3).
namespace TS { class Shape; }
class ESShapeInstance : public TS::ShapeInstance   // was AimObj (esshape 2026-11-23: the retail class ESShapeInstance, RTTI)
{
public:
   char pad108[0x168 - sizeof(TS::ShapeInstance)];
   TS::MaterialList matList;               // +0x168
   char pad198[0x1bc - 0x198];
   ESShapeInstance(const Resource<TS::Shape> &res, ResourceManager &rm);   // 0x4bbf94 (signature from esShapeInstance.cpp, esshape 2026-11-23; was AimObj(Resource<X> *, ResourceManager *))
   void pushCollisionDetail();                      // 0x4bc09c, 0x4bc784, 0x4bc0e0, 0x4bc7c4, 0x4bca50, 0x4bca18: AimObj methods of another file, render-time (GUESS names 0.1)
   void sub_4bc784(bool on);
   void popCollisionDetail();
   void useCurrentMats();
   int  selectDetailAll(TS::RenderContext &rc, int minDetail, int maxDetail);
   void setDetailScaleAll(float t);
};
typedef ESShapeInstance AimObj;   // the stand-in name the vehicle/staticShape files use

class StaticShape : public SimTSShape
{
public:
   typedef SimTSShape Parent;
   bool        resolveFns;                 // +0x334
   char        pad335[3];
   int         lastDamager;                // +0x338
   char        idString[8];                // +0x33c
   const char *className;                  // +0x344
   char       *fn[6];                      // +0x348 .. 0x35c (onAdd, onAttacked, onEnabled, onDisabled, onDestroyed, onScan)
   char        queryId;                    // +0x360
   char        queryOk1;                   // +0x361
   char        queryOk2;                   // +0x362
   char        pad363;
   SSRenderImage image;                    // +0x364
   SimCollisionTS3Image collImage;         // +0x594
   AimObj     *shapeInst;                  // +0x5fc
   TS::PartInstance  *hulkInst;            // +0x600
   unsigned char facesAlive;               // +0x604
   unsigned char facesDestroyed;            // +0x605
   unsigned char translucent;              // +0x606
   char        noCollide;                  // +0x607 (IDITG_DISABLECOLLISIONS, GUESS name 0.5: read/written by inspectRead/Write, gates the collision query)
   char        flag608;                    // +0x608 (set by onSimEditEvent from the event's state byte, GUESS name 0.3: the collision query ignores noCollide while it is set)
   char        pad609[3];
   AnimSlot    anim[8];                    // +0x60c
   float       f66c;                       // +0x66c
   char        flag670;
   char        smokeOn;                    // +0x671
   char        pad672[2];
   float       damageLimit;                // +0x674
   float       selfDamage;                 // +0x678
   char        flag67c;
   char        hasHulk;                    // +0x67d
   char        exploding;                  // +0x67e
   char        destroyedNotified;          // +0x67f
   float       selfDestructDelay;          // +0x680
   int         effectId[3];                // +0x684
   Point3F     effectOffset[3];            // +0x690 (IDITG_EXPOFFSET, inspectRead/Write; GUESS name 0.5)
   float       effectTime[3];              // +0x6b4 (IDITG_EXPTIME)
   int         explId[3];                  // +0x6c0
   Point3F     explPos[3];                 // +0x6cc
   int         explTime[3];                // +0x6f0
   int         explDelay[2];               // +0x6fc
   SimObject  *explObj[3];                 // +0x704
   float       debrisId;                   // +0x710 (IDITG_EXPLODEIMPULSE, a float: 500.0; name kept from part 1, unused there)
   Point3F     impulseOffset;              // +0x714 (IDITG_IMPULSEOFFSET)
   float       f720;                       // +0x720
   float       f724;                       // +0x724
   float       f728;                       // +0x728
   float       f72c;                       // +0x72c
   float       f730;                       // +0x730
   char       *tagName1;                   // +0x734 (a script define name; onAdd resolves it into tagVal1 and frees it)
   char       *tagName2;                   // +0x738
   int         tagVal1;                    // +0x73c
   int         tagVal2;                    // +0x740
   int         i744;                       // +0x744
   int         nodeIndex;                  // +0x748
   Point3F     nodeOffset;                 // +0x74c
   Vector<TargetEntry> targets;            // +0x758

   // ---- members written in staticShape_p1.cpp (retail address) ----
   void  setupImage();                                               // 0x450448 (GUESS name 0.2)
   void  fnLookup(const char *fn, const char *name, char **result);  // 0x4504cc (twin job01)
   const char *callFn(int argc, char **fn, ...);                         // 0x4507bc (GUESS name 0.3; cdecl varargs: this is the first stack argument)
   void  initNode(int slot);                                         // 0x45082c (GUESS name 0.2)
   void  playAnimSequence(int seq, char flag);                       // 0x4508a4 (strings: "StaticShape::playAnimSequence: ...")
   void  stopAnimSequence(int seq);                                  // 0x450914
   void  setAnimSequence(int seq, float pos);                       // 0x450948
   void  initCollision();                                            // 0x4509b4 (GUESS name 0.2)
   void  setupHulk(ResourceManager *rm);                                  // 0x451100 (GUESS name 0.3: builds the part instance of the destroyed shape)
   void  updateFaces();                                              // 0x4513a8 (GUESS name 0.2)
   bool  onTargeteurChangedEvent(const SimEvent *ev);                // 0x451448 (script name "Targeteur", the event 0x452)
   bool  onSimMessageEvent(const SimMessageEvent *ev);               // 0x45152c
   bool  onScanEvent(const SimEvent *ev);
   bool  onSimEditEvent(const SimEvent *ev);                         // 0x453da4 (parameter type kept as part 1 calls it)                            // 0x4515b8
   bool  onDamageEvent(const SimDamageEvent *ev);                    // 0x451604 (event 0x433; GUESS name)
   bool  onEvent420(const SimEvent *ev);                             // 0x4516e4 (event 0x420; GUESS name)
   bool  onQuery493(SimQuery *q);                                    // 0x451768
   bool  onQuery494(SimQuery *q);                                    // 0x4517a8
   bool  onQuery495(SimQuery *q);                                    // 0x451800
   void  playExplosion(int which);                                   // 0x4522a4 (GUESS name 0.3)
   void  startDestruction();                                         // 0x452428 (GUESS name 0.3)
   void  postToManager(SimEvent *ev);                                // (inline in retail, GUESS 0.2: SimManager::postEvent(SimObject *, SimEvent *) with the virtual call)
   void  postSelfDestruct();                                         // 0x4525ec (GUESS name 0.3)
   void  spawnDebrisBurst();                                         // 0x4526e4 (GUESS name 0.3)

   // later runs: 0x454a78 (scan helper), 0x453db8, 0x454064 (queries 0x402, 0x407), 0x457104
   const char *sub_454a78(int a);
   bool  sub_453db8(SimQuery *q);
   bool  sub_454064(SimQuery *q);
   void  sub_457104();
   // ---- members written in staticShape_p2.cpp (retail address) ----
   void  sub_4573e8(const char *name);                               // 0x4573e8 (a later run: sets tagName1/tagVal1 from an inspector string; GUESS)
   void  sub_457480(const char *name);                               // 0x457480 (same for tagName2/tagVal2)
   void  inspectRead(Inspect *insp);                                 // 0x4527d4 (slot 11, retail name StaticShape::inspectRead)
   void  inspectWrite(Inspect *insp);                                // 0x4531cc (slot 12; Ghidra put a false start at 0x45323e inside it)
   bool  hasTargetValue(int value);                                  // 0x454a20 (GUESS name 0.3: does a target entry carry this value)
   int   findTarget(int id);                                         // 0x454a54 (GUESS name 0.3: index of the entry with this object id, -1)

   // ---- members written in staticShape_p3.cpp (the tail of the file, retail 0x454b74-0x457720) ----
   StaticShape();                                                    // 0x44ff7c (part 1 range, not written: it emits the vtable; declared here because TaggedClass<StaticShape>::create calls it)
   static Persistent::TaggedClass<StaticShape> t;                    // 0x6ba164 (retail static table: tag 0x100; getClass 0x44ff74 returns its address)
   virtual Persistent::AbstractTaggedClass *getClass();              // slot 5, 0x44ff74 (part 1 range, not written)
   DWORD packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream);   // slot 25, 0x454b74
   void  unpackUpdate(Net::GhostManager *gm, BitStream *stream);     // slot 26, 0x4553b0 (the brief calls it read; it reads a BitStream)
   Persistent::Base::Error read(StreamIO &sio, int version, int user);    // slot 0, 0x4563cc
   Persistent::Base::Error write(StreamIO &sio, int version, int user);  // slot 1, 0x456aa8
   int   version();                                                  // slot 2, 0x4570e8
   bool  processArguments(int argc, const char **argv);              // slot 10, 0x457074
   int   sub_4573b8();                                               // 0x4573b8 (GUESS name 0.3: the tag id of the first name: tagVal1 or a default by the type flag 0x800000)

   // ---- virtuals this file defines (retail vtable 0x6ba520 slot) ----
   virtual bool processEvent(const SimEvent *);                      // slot 8, 0x4513ec
   virtual bool processQuery(SimQuery *);                            // slot 9, 0x45171c
   virtual bool onAdd();                                             // slot 13, 0x451858
   virtual void onRemove();                                          // slot 14, 0x4519e4
   virtual void onDeleteNotify(SimObject *);                         // slot 18, 0x450408
   virtual void buildContainerBox(const TMat3F &mat, Box3F *box);    // slot 49, 0x450b0c
   virtual void spawnExplosion();                                    // slot 55, 0x451aa8
   virtual void shapeFlagsChanged();                                 // slot 56, 0x450d9c
   virtual void setDamageParent(SimShapeGroupRep *);                 // slot 57, 0x451a34
   virtual void clearDamageParent();                                 // slot 58, 0x451a5c
   virtual void acceptForwardedDamage(const double);                 // slot 59, 0x451a70
   virtual void unloadingResources();                                // slot 61, 0x450fbc
   virtual void loadedResources();                                   // slot 62, 0x45104c
   virtual void fnResolve();                                         // slot 65, 0x4506d0
   virtual void animationParamsChanged();                            // slot 63, 0x451244
   virtual void playingAnimationsChanged(const UInt8 oldPlaying);    // slot 64, 0x451324
   virtual void setQueryId(char id);                                 // slot 66, 0x4570f0 (GUESS name 0.3: stores the byte given to queries, sends mask 0x80000)
};
#endif

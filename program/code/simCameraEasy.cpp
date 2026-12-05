// Reconstruction (Starsiege-only; draft of the SimCameraEasy source, retail 1.000 0x408800-0x40c06c, communal tail to 0x40c6a0 (renderimage run 2026-12-01); every name is a GUESS, see simCameraEasy_p.h).
// Exact parts that can be swapped are in simCameraEasy_pN.cpp; this file holds the rest (not swapped).
//
// File bounds (camEasy, 2026-11-26). Start 0x408800: the same helper set as the orbit file (CamAxis::get 0x408800 = refresh + load of +0x44, then the small inline probes
// 0x408810/0x408824/0x40898c and the Timer callers 0x4088d0), not written (the delinker keeps it from retail); the orbit file's block of inline destructors ends at
// 0x408800 (simCameraOrbit.cpp). The first user of the vtable 0x6b54c8 is the constructor 0x4089ac (SimObject::SimObject + Timer + six CamAxis ctors).
// The file holds, in order: constructor, destructor 0x4090ac, the sae loader/unloader, processEvent 0x409220, updateSpeeds, onAdd, setTarget, the per-frame
// functions 0x4095c8-0x40b5d0 (strings "EasyCameraFOV", "EasyCameraSpeed"), the event SimCameraEasyEvent (0x40b74c-0x40b9f8: pack 0x40b7c8, unpack 0x40b8b0 with the
// literal "easyCamera"), the TaggedClass block 0x40b9f8-0x40bed8 (strings "LETED", "%8d %s\n") and the type descriptors 0x40befc..0x40c06c (SimCameraEasy at 0x40befc is
// the first one, so the file's type-descriptor block runs to 0x40c06c; the group 0x40c06c-0x40c0a8 (SimCameraEasy, VectorPtr<SimRenderImage*>, SimGroup) is still this file's:
// a file end follows only in 62% of such blocks, the next file starts no earlier than 0x40c0a8 where SimCollisionTerrImage's deleting destructor 0x40c0a8 sits).
// Literals (data from 0x6b5387): "camera.sae", "Camera" twice (retail pools nothing here), then "EasyCameraFOV", "EasyCameraSpeed" ... and the focusCamera strings
// 0x6b53d9-0x6b5445, "easyCamera", "%8d %s\n".
// Why processEvent is not swapped: case 0x403 uses dynamic_cast<SimGui::TSControl*> whose type descriptor sits at 0x40ba50 inside this file (between the TaggedClass block and
// the event code): a part holding it would need the rest of the end block. loadSae/unloadSae own the literal "camera.sae" (0x6b5387) which ends off a dword boundary
// (0x6b5392) and cannot be a part without processEvent's literals.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraEasy_p.h"
#include "actionCoordinator.h"   // ActionCoordinator::find, getFade, cameraState (W-052; were the stand-ins SceneState/sceneOf/cameraFill)
#include "simCameraEvents_p.h"         // SimCameraEasyEvent (W-049)
#include "playerPacketStream_p.h"      // PlayerPacketStreamClient (W-049: was a stand-in in simCameraOrbit.h)
#include "simGuiTSCtrl.h"
#include <string.h>
#include "simAction.h"   // SimActionHandler::push/pop 0x58b24c/0x58b2f8

// 0x4090f8 (GUESS name 0.3): loads camera.sae and registers it with the manager's object 1 (as the orbit's loadSae 0x406bf4)
void SimCameraEasy::loadSae()
{
   if (hudExtra || playback)
   {
      if (!bool(sae))
      {
         SimManager *m = manager;
         SimObject *o = m->findObject(2);
         ResourceManager *rm = o ? ((ResHolder *)o)->rm : 0;
         sae = rm->load("camera.sae", true);
      }
      if (bool(sae))
      {
         SimManager *m = manager;
         ((SimActionHandler *)m->findObject(1))->push(this, (SimActionMap *)sae)   /* was soundAnimRegister */;
      }
   }
}

// 0x4091cc (GUESS name 0.3)
void SimCameraEasy::unloadSae()
{
   if (bool(sae))
   {
      SimManager *m = manager;
      ((SimActionHandler *)m->findObject(1))->pop(this, (SimActionMap *)sae)   /* was soundAnimUnregister */;
   }
}

// the event 0x405 (GUESS): carries the camera transform at +0x20
struct XformEvent : public SimEvent { TMat3F tm; };

// 0x409220 (slot 8)
bool SimCameraEasy::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case 0x447:
         return onEasyEvent(event);
      case 0x40b:   // SimActionEventType
      {
         const SimActionEvent *e = static_cast<const SimActionEvent *>(event);
         switch (e->action)
         {
            case 0x7a12e:
            case 0x7a134:
               axisSet(&ax1, e->device, e->fValue);
               break;
            case 0x7a12d:
               axisSet(&ax0, e->device, e->fValue);
               break;
            case 0x7a12f:
               axisSet(&ax2, e->device, e->fValue);
               break;
            case 0x7a130:
               axisSet(&ax3, e->device, e->fValue);
               break;
            case 0x7a131:
               axisSet(&ax5, e->device, e->fValue);
               break;
            case 0x7a132:
               axisSet(&ax4, e->device, e->fValue);
               break;
            case 0x7a135:
               toggle = !toggle;
               break;
            default:
               return false;
            case 0x7a133:
               break;
         }
         return true;
      }
      case 0x405:   // SimObjectTransformEventType (GUESS): the camera position comes with the event
         {
            const XformEvent *x = static_cast<const XformEvent *>(event);
            tmat = x->tm;
         }
         return true;
      case 0x403:
      {
         unkb8 = 0;
         active = true;
         SimGui::TSControl *ts = dynamic_cast<SimGui::TSControl *>(manager->findObject(0x28b));
         if (ts)
         {
            ts->setObject(this, 0);
            CMDConsole::getLocked()->setVariable("Camera", getName());
         }
         break;
      }
      case 0x414:   // SimCameraMountEventType
         unkb8 = 0;
         active = true;
         if (!mode)
            loadSae();
         setTarget(*(SimObject **)((char *)event + 0x20));
         CMDConsole::getLocked()->setVariable("Camera", getName());
         break;
      case 0x402:
      case 0x415:   // SimCameraUnmountEventType
         mode = 0;
         memset(&aim, 0, 0x28);
         active = false;
         unloadSae();
         break;
   }
   return false;
}

// ---- the event (retail RTTI SimCameraEasyEvent, 76 B, type 0x447; ctor 0x40b754, pack 0x40b7c8, unpack 0x40b8b0) -----------------------------------------
// GUESS 0.3: posted by the console/mission code to start one of the camera modes; the fields mirror the camera's EasyAim block (mode, two objects, int, float, two points).
// (the class: simCameraEvents_p.h, moved there W-049, 2026-11-28: PlayerManager.h needs it too)

// 0x40b754
SimCameraEasyEvent::SimCameraEasyEvent()
{
   type = 0x447;
   mode = 0;
   e4 = 0;
   obj1 = 0;
   obj2 = 0;
   e8 = 0;
   pa.x = pa.y = pa.z = 0.0f;
   pb.x = pb.y = pb.z = 0.0f;
}

// 0x40b7c8
void SimCameraEasyEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   Net::GhostManager *gm = ps->getGhostManager();
   bs->writeInt(mode, 4);
   int gi = -1;
   if (obj1)
      gi = gm->getGhostIndex(obj1);
   if (bs->writeFlag(gi != -1))
      bs->writeInt(gi, 10);
   gi = -1;
   if (obj2)
      gi = gm->getGhostIndex(obj2);
   if (bs->writeFlag(gi != -1))
      bs->writeInt(gi, 10);
   bs->writeInt(e4, 4);
   float f = e8;
   bs->write(4, &f);
   bs->write(0xc, &pa);
   bs->write(0xc, &pb);
}

// 0x40b8b0
void SimCameraEasyEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   Net::GhostManager *gm = ps->getGhostManager();
   mode = bs->readInt(4);
   if (bs->readFlag())
      obj1 = gm->resolveGhost(bs->readInt(10));
   if (bs->readFlag())
      obj2 = gm->resolveGhost(bs->readInt(10));
   e4 = bs->readInt(4);
   bs->read(4, &e8);
   bs->read(0xc, &pa);
   bs->read(0xc, &pb);
   address.set(manager->findObject("easyCamera"));
}

// 0x40b5d0 (GUESS name 0.2): the event 0x447 starts a camera mode (not while a recording plays back); each starter is followed by focusCamera("easyCamera"), mode 6 gives the focus back
bool SimCameraEasy::onEasyEvent(const SimEvent *event)
{
   PlayerPacketStreamClient *p = (PlayerPacketStreamClient *)manager->findObject(0x27c);
   bool pb = p->isPlayback();
   if (pb)
      return true;
   const SimCameraEasyEvent *e = static_cast<const SimCameraEasyEvent *>(event);
   // the descriptor 0x4075e8 is SimMovement's (lead 2026-11-23, see the orbit's restoreTarget), the source type 0x40770c as in the orbit: SimObject
   SimMovement *v1 = dynamic_cast<SimMovement *>((SimObject *)e->obj1);
   SimMovement *v2 = dynamic_cast<SimMovement *>((SimObject *)e->obj2);
   switch (e->mode)
   {
      case 1:
         startMode1(v1, v2, e->e8, e->e4);
         Console->evaluate("focusCamera(\"easyCamera\");", true, 0, 0);
         break;
      case 2:
         startMode2(v1, v2, (Point3F *)&e->pa);
         Console->evaluate("focusCamera(\"easyCamera\");", true, 0, 0);
         break;
      case 4:
         startMode4(v1, (Point3F *)&e->pa, (Point3F *)&e->pb);
         Console->evaluate("focusCamera(\"easyCamera\");", true, 0, 0);
         break;
      case 5:
         startMode5(v1, (Point3F *)&e->pa, (Point3F *)&e->pb);
         Console->evaluate("focusCamera(\"easyCamera\");", true, 0, 0);
         break;
      case 6:
         Console->evaluate("focusCamera(\"player\");", true, 0, 0);
   }
   return true;
}

// 0x40a1cc (slot 18)
void SimCameraEasy::onDeleteNotify(SimObject *object)
{
   if (object == aim.obj2 || object == aim.obj1)
   {
      clearMode();
      Console->evaluate("focusCamera(\"player\");", true, 0, 0);
   }
}

// ---- functions that are exact or near but cannot be parts (see the notes in the report) ---------------------------------------------------------------
// 0x409860 (processQuery case 0x401): hands out the camera transform
bool SimCameraEasy::onSimObjectTransformQuery(SimObjectTransformQuery *q)
{
   q->tmat = tmat;
   q->tmat.flags |= 3;
   return true;
}

// 0x409dac (GUESS name 0.3; playerPacketStream calls it by this name as a free function; the orbit's sub_406504 is the sibling): writes the recorded state of the camera
// sub_409dac left (97.9%): retail cmp [mode],0; ours mov eax,[mode]/test. Tried !mode, local copy, && true, inverted early-return (worse).
void sub_409dac(SimObject *cam, StreamIO *sio)
{
   SimCameraEasy *c = (SimCameraEasy *)cam;
   if (c->mode == 0)
   {
      unsigned char a = 1;
      sio->write(1, &a);
   }
   else
   {
      unsigned char z = 0;
      sio->write(1, &z);
      return;
   }
   unsigned char b = 1;
   sio->write(1, &b);
   c->updateSpeeds();
   if (c->unkb8++ % 0x1e == 0)
   {
      unsigned char t = 1;
      sio->write(1, &t);
      sio->write(0x34, &c->tmat);
   }
   else
   {
      unsigned char z = 0;
      sio->write(1, &z);
   }
   sio->write(0xc, &c->spd0);
   sio->write(0xc, &c->spd3);
}

// the transform of a SimCollideable (+0x94, Tribes simCollideable.h) as the aim object's frame; the member is protected in the class
struct XformView { char pad[0x94]; TMat3F tm; };

// 0x40b41c (GUESS name 0.3): mode 4: a point in the target's frame (q transformed by the target's transform) clamped above the ground
void SimCameraEasy::startMode4(SimObject *a, Point3F *p, Point3F *q)
{
   float h;
   bool _pc1 = a != 0;
   if (_pc1)
   {
      unloadSae();
      mode = 4;
      setAims(a, 0);
      aim.pa = *p;
      m_mul(*q, ((XformView *)a)->tm, &aim.pb);
      if (groundZ(&aim.pb, &h) && aim.pb.z <= h)
         aim.pb.z = h + q->z;
      recordStart();
   }
}

// 0x40b570 (GUESS name 0.3): the terrain height under a point (the terrain is the manager's object 8; as the orbit's terrainHeight)
bool SimCameraEasy::groundZ(Point3F *pos, float *z)
{
   SimTerrain *terr = (SimTerrain *)manager->findObject(8);
   CollisionSurface surf;
   if (terr)
   {
      Point2F p2;
      p2.x = pos->x;
      p2.y = pos->y;
      if (terr->getSurfaceInfo(p2, &surf))
      {
         *z = surf.position.z;
         return true;
      }
   }
   return false;
}

// Draft, NOT exact (65% by funcdiff, one round: retail copies world into the vector component by component and compares through eax, 796 B against 644 B):
// 0x40a1f8 (GUESS name 0.3): the camera sits at aim.pb and looks at aim.pa of the object aim.obj1 (aim.pa in that object's frame); the rows of the matrix are right, forward, up
void SimCameraEasy::tickMode4()
{
   SimObjectTransformQuery q;
   aim.obj1->processQuery(&q);
   Point3F world;
   m_mul(aim.pa, q.tmat, &world);
   Point3F fwd = world;
   fwd -= aim.pb;
   if (fwd.x == 0 && fwd.y == 0 && fwd.z == 0)
   {
      fwd.x = 0;
      fwd.y = 1.0f;
      fwd.z = 0;
   }
   else
   {
      float f = 1.0f / fwd.len();
      fwd.x = f * fwd.x;
      fwd.y = f * fwd.y;
      fwd.z = f * fwd.z;
   }
   Point3F right;
   if (fwd.x == 0 && fwd.y == 0)
   {
      right.x = 1.0f;
      right.y = 0;
      right.z = 0;
   }
   else
   {
      right.y = -fwd.x;
      right.x = fwd.y;
      right.z = 0;
      float f = 1.0f / right.len();
      right.x = f * right.x;
      right.y = f * right.y;
      right.z = f * right.z;
   }
   Point3F up;
   m_cross(right, fwd, &up);
   if (up.x == 0 && up.y == 0 && up.z == 0)
   {
      up.x = 0;
      up.y = 0;
      up.z = 1.0f;
   }
   else
   {
      float f = 1.0f / up.len();
      up.x = f * up.x;
      up.y = f * up.y;
      up.z = f * up.z;
   }
   tmat.setRow(0, right);
   tmat.setRow(1, fwd);
   tmat.setRow(2, up);
   tmat.p.x = aim.pb.x;
   tmat.p.y = aim.pb.y;
   tmat.p.z = aim.pb.z;
   keepAboveGround();
}


// ---- constructor / destructor (vtable 0x6b54c8: a part holding them must hold the whole class, so they are not swappable) -----------------------------------
// the file's initialised data (0x6b52c8-0x6b52d4, read from the retail exe): 100.0, 1.5, 5.0 and an int counter 0 (the camera query counts to 100 with it)
float gEasyGain0 = 100.0f;   // 0x6b52c8 (GUESS name 0.2): the initial gain of the first three axes
float gEasyGain1 = 1.5f;     // 0x6b52cc (GUESS name 0.2): the initial gain of the last axis
float gEasyUnk = 5.0f;       // 0x6b52d0 (GUESS name 0.1)
int   gEasyCount = 0;        // 0x6b52d4 (GUESS name 0.2): counts the camera queries (the matrix is re-normalised every 100th)

// 0x4089ac
SimCameraEasy::SimCameraEasy()
{
   mode = 0;
   active = false;
   toggle = false;
   gain0 = gEasyGain0;
   gain1 = gEasyGain1;
   tmat.identity();
   ax0.sub_483a8c(false, 1.0f, 1.0f);
   ax0.sub_483bd0(true, 0, 0, 0);
   ax0.sub_483c9c(true, 0, 0, 0);
   ax0.sub_483b04(true, 0, 0, 20.0f);
   ax1 = ax0;
   ax2 = ax0;
   ax3 = ax0;
   ax4 = ax0;
   ax5 = ax0;
   unkb8 = 0;
   pm = 0;
   playback = false;
   memset(&aim, 0, 0x28);
}

// 0x4090ac (slot 7)
SimCameraEasy::~SimCameraEasy()
{
}

// 0x4095c8 (GUESS name 0.3; draft, one round): the camera query. Reads EasyCameraFOV, steps the mode by the time since the last query, re-orthonormalises the matrix on every
// 100th query, then fills the camera info like the orbit's query and moves the listener.
bool SimCameraEasy::onSimCameraQuery(SimCameraQuery *query)
{
   fov = CMDConsole::getLocked()->getFloatVariable("EasyCameraFOV", 0.6f);
   float dt;
   if (isLive())
   {
      dt = timer.getElapsed();
      if (dt > 0.5f)
         dt = 0.5f;
      timer.reset();
   }
   else
   {
      SimTime now = manager->getCurrentTime();
      dt = now - lastTime;
      lastTime = now;
   }
   tick(dt);
   gEasyCount = (gEasyCount + 1) % 100;
   if (gEasyCount == 0)
   {
      Point3F c0, c1, c2;
      c0.x = tmat.m[0][0];
      c0.y = tmat.m[1][0];
      c0.z = tmat.m[2][0];
      c1.x = tmat.m[0][1];
      c1.y = tmat.m[1][1];
      c1.z = tmat.m[2][1];
      m_cross(c0, c1, &c2);
      m_cross(c2, c0, &c1);
      float f = 1.0f / c0.len();
      c0.x = f * c0.x;
      c0.y = f * c0.y;
      c0.z = f * c0.z;
      f = 1.0f / c1.len();
      c1.x = f * c1.x;
      c1.y = f * c1.y;
      c1.z = f * c1.z;
      f = 1.0f / c2.len();
      c2.x = f * c2.x;
      c2.y = f * c2.y;
      c2.z = f * c2.z;
      tmat.m[0][0] = c0.x;
      tmat.m[1][0] = c0.y;
      tmat.m[2][0] = c0.z;
      tmat.m[0][1] = c1.x;
      tmat.m[1][1] = c1.y;
      tmat.m[2][1] = c1.z;
      tmat.m[0][2] = c2.x;
      tmat.m[1][2] = c2.y;
      tmat.m[2][2] = c2.z;
      tmat.flags &= ~4;
   }
   query->cameraInfo.fov = fov;
   query->cameraInfo.nearPlane = 0.4f;
   query->cameraInfo.farPlane = SimTerrain::CurrentScopeDistance > 0.0f ? SimTerrain::CurrentScopeDistance : 1e7f;
   query->cameraInfo.tmat = tmat;
   query->cameraInfo.tmat.flags |= 3;
   ActionCoordinator::find(manager)->getFade(&query->cameraInfo);
   Sfx::Manager *sfx = Sfx::Manager::find(manager);
   if (sfx)
      sfx->setListenerTransform(query->cameraInfo.tmat, vel);
   return true;
}

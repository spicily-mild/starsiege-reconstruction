// Reconstruction (Starsiege-only; partial file p4 of the SimCameraEasy source, retail 1.000 0x409e84-0x40a1cc: recordStart, the recording reader sub_409fdc and clearMode (the writer sub_409dac 0x409dac stays in simCameraEasy.cpp: 97.9%); no literals).
// The class is declared in simCameraEasy_p.h (names are GUESSES, see there); bounds and evidence of the whole file: simCameraEasy.cpp.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraEasy_p.h"
#include "playerPacketStream_p.h"      // PlayerPacketStreamClient (W-049: was a stand-in in simCameraOrbit.h)
#include <string.h>

// 0x409e84 (GUESS name 0.3): when the mode starts and the game is being recorded: the mode, its two objects (net indices) and parameters go into the recording
void SimCameraEasy::recordStart()
{
   PlayerPacketStreamClient *p = (PlayerPacketStreamClient *)manager->findObject(0x27c);
   if (!p->isServer && p->getOwner()->getStreamMode() == Net::PacketStream::RecordMode && p->recordingOk)   // was !p->offline && p->conn->mode == 2 && p->flag81 (stand-in fields, W-049; isRecording() materialises a bool here)
   {
      StreamIO *s = sub_41a498((RecordHost *)p, (Vehicle *)this);
      unsigned char a = 1;
      s->write(1, &a);
      unsigned char b = 0;
      s->write(1, &b);
      int m = mode;
      s->write(4, &m);
      if (aim.obj1 != 0)
      {
         int i = ((SimNetObject *)aim.obj1)->getNetIndex();
         s->write(4, &i);
      }
      else
      {
         int z = 0;
         s->write(4, &z);
      }
      if (aim.obj2 != 0)
      {
         int i = ((SimNetObject *)aim.obj2)->getNetIndex();
         s->write(4, &i);
      }
      else
      {
         int z = 0;
         s->write(4, &z);
      }
      int e4 = aim.unke4;
      s->write(4, &e4);
      float e8 = aim.unke8;
      s->write(4, &e8);
      s->write(0xc, &aim.pa);
      s->write(0xc, &aim.pb);
   }
}

// 0x409fdc (GUESS name 0.3; playerPacketStream calls it by this name; sibling of the orbit's sub_40682c): reads what sub_409dac/recordStart wrote
void sub_409fdc(SimObject *cam, StreamIO *sio)
{
   SimCameraEasy *c = (SimCameraEasy *)cam;
   char hdr;
   sio->read(1, &hdr);
   if (hdr)
   {
      char kind;
      sio->read(1, &kind);
      if (kind)
      {
         char t;
         sio->read(1, &t);
         if (recordOnly)
         {
            char dummy[0x34];
            if (t)
               sio->read(0x34, dummy);
            sio->read(0xc, dummy);
            sio->read(0xc, dummy);
         }
         else
         {
            if (t)
               sio->read(0x34, &c->tmat);
            sio->read(0xc, &c->spd0);
            sio->read(0xc, &c->spd3);
         }
      }
      else
      {
         Net::GhostManager *gm = (Net::GhostManager *)c->getMgr()->findObject(0x25);
         int m;
         sio->read(4, &m);
         EasyAim a;
         memset(&a, 0, 0x28);
         int i1;
         sio->read(4, &i1);
         if (i1)
            a.obj1 = gm->resolveGhost(i1);
         int i2;
         sio->read(4, &i2);
         if (i2)
            a.obj2 = gm->resolveGhost(i2);
         sio->read(4, &a.unke4);
         sio->read(4, &a.unke8);
         sio->read(0xc, &a.pa);
         sio->read(0xc, &a.pb);
         if (!recordOnly)
         {
            c->setAims(a.obj1, a.obj2);
            c->aim = a;
            c->mode = m;
         }
      }
   }
}

// 0x40a1ac (GUESS name 0.3)
void SimCameraEasy::clearMode()
{
   memset(&aim, 0, 0x28);
   mode = 0;
}

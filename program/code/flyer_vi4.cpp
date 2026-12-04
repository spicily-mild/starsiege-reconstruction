// Reconstruction (partial file of the Flyer, Starsiege-only; retail 1.000 0x441d04: readPacketControlled, 936 B). The reader of writePacketControlled 0x44181c (flyer_vi3.cpp): the
// Vehicle part, the aim (two 10 bit values), the six 16 bit values (three euler angles that rebuild the pose, three angular velocities) and a last block that copies
// the pose at +0x94 to +0xc0c and reads a position into it. A vehicle with the flag at +0xd5c set keeps its pose and angular velocity z. Names GUESSES (0.2-0.3).
#include "code/flyer_vi.h"
#include "bitstream.h"
#include "streamio.h"

// 0x441d04 (vtable slot 74, retail name readPacketControlled)
void Flyer::readPacketControlled(BitStream *stream)
{
   int i;
   TMat3F saved;
   float savedAvZ;
   if (flagD5c)
   {
      saved = xform;
      savedAvZ = aVelocity.z;
   }
   Vehicle::readPacketControlled(stream);
   if (stream->readFlag())
   {
      i = stream->readInt(10);
      aimVec.x = (float)(1.0L / 1022.0L * i * 2.0f * v450.x - v450.x);
      i = stream->readInt(10);
      aimVec.y = (float)(1.0L / 1022.0L * i * 2.0f * v450.x - v450.x);
      setMaskBits(0x20);
   }
   if (stream->readFlag())
   {
      EulerF e;
      Point3F av;
      i = stream->readInt(16);
      e.x = (float)((double)(1.0L / 65534.0L * i) * 6.283185307179586 - 3.14159265358979323846);
      i = stream->readInt(16);
      e.y = (float)((double)(1.0L / 65534.0L * i) * 6.283185307179586 - 3.14159265358979323846);
      i = stream->readInt(16);
      e.z = (float)((double)(1.0L / 65534.0L * i) * 6.283185307179586 - 3.14159265358979323846);
      i = stream->readInt(16);
      av.x = (float)((double)(1.0L / 65534.0L * i) * 6.283185307179586 - 3.14159265358979323846);
      i = stream->readInt(16);
      av.y = (float)((double)(1.0L / 65534.0L * i) * 6.283185307179586 - 3.14159265358979323846);
      i = stream->readInt(16);
      av.z = (float)((double)(1.0L / 65534.0L * i) * 6.283185307179586 - 3.14159265358979323846);
      if (!flagD5c)
      {
         setPosition(TMat3F(e, xform.p), true);
         aVelocity = av;
      }
   }
   if (flagD5c)
   {
      aVelocity.z = savedAvZ;
      setPosition(saved, true);
   }
   if (stream->readFlag())
   {
      poseC0c = *(TMat3F *)((char *)this + 0x94);
      ((StreamIO *)stream)->read(4, &poseC0c.p.x);
      ((StreamIO *)stream)->read(4, &poseC0c.p.y);
      ((StreamIO *)stream)->read(4, &poseC0c.p.z);
   }
}

# applies the pending sensor_w15_p.h additions (the include guard hook refuses writes while a check_state runs); run from the repo root
p='recon/include/sensor_w15_p.h'
s=open(p).read()
if 'SensorHost' not in s:
    s=s.replace("// one registered consumer","""// the object a Sensor points at (retail +0xb4 float, then two 0x30 B mode records at +0xb8, indexed by Sensor::on; 0x54d6d0 and 0x54d938 read them;
// layout from those functions, member names GUESSES 0.1)
struct SensorMode { float base; float range; float w[10]; };   // +0xb8, +0xbc, +0xc0..+0xe4
struct SensorHost { int id; char pad04[0xb0]; float f_b4; SensorMode modes[2]; };
// the reply of query 0x493 (staticShape_p.h Query493 with the fields typed as the sensor reads them)
struct SensorQuery { int type; unsigned mask; char id; char pad9[3]; float sig; float g10; float g14; unsigned flags; };   // +0x18 flags
// one registered consumer""")
    s=s.replace("   EnergyHost *ref;               // +0 (0x54de0c / 0x54de90 read +0xb4)","   SensorHost *ref;               // +0 (0x54de0c / 0x54de90 read +0xb4)")
    s=s.replace("   void sub_54de90();             // 0x54de90","   void sub_54de90();             // 0x54de90\n   bool sub_54d6d0(SensorQuery *q, Point3F *delta, float dist);   // 0x54d6d0 (GUESS 0.2: does the sensor pick the contact up)")
    open(p,'w').write(s)

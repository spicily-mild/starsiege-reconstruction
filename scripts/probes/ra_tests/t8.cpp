struct E { int type; int a, b, c, d, e, f, g; int ids[8]; int count; };
struct M { virtual void post(void *); virtual int id(); virtual void add(void*); virtual void x(int); };
extern M *mgr; extern int c1,c2,c3,c4,c5,c6; extern void g1(int); extern void g2(const E*); extern void *mk(int); extern void use(void*, int);
int __fastcall f(const E *event)
{
   switch (event->type)
   {
      case 10000:
      {
          const E *v = (const E*)mk(10);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); 
         break;
      }
      case 11000:
      {
          const E *v = (const E*)mk(11);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); 
         break;
      }
      case 12000:
      {
          const E *v = (const E*)mk(12);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); 
         break;
      }
      case 13000:
      {
          const E *v = (const E*)mk(13);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); 
         break;
      }
      case 14000:
      {
          const E *v = (const E*)mk(14);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); 
         break;
      }
      case 15000:
      {
          const E *v = (const E*)mk(15);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); 
         break;
      }
      case 16000:
      {
          const E *v = (const E*)mk(16);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); 
         break;
      }
      case 17000:
      {
          const E *v = (const E*)mk(17);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); 
         break;
      }
      case 18000:
      {
          const E *v = (const E*)mk(18);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); 
         break;
      }
      case 19000:
      {
          const E *v = (const E*)mk(19);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); 
         break;
      }
      case 20000:
      {
          const E *v = (const E*)mk(20);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); 
         break;
      }
      case 21000:
      {
          const E *v = (const E*)mk(21);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); 
         break;
      }
      case 22000:
      {
          const E *v = (const E*)mk(22);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); 
         break;
      }
      case 23000:
      {
          const E *v = (const E*)mk(23);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); 
         break;
      }
      case 24000:
      {
          const E *v = (const E*)mk(24);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); 
         break;
      }
      case 25000:
      {
          const E *v = (const E*)mk(25);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); 
         break;
      }
      case 26000:
      {
          const E *v = (const E*)mk(26);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); 
         break;
      }
      case 27000:
      {
          const E *v = (const E*)mk(27);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); 
         break;
      }
      case 28000:
      {
          const E *v = (const E*)mk(28);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); 
         break;
      }
      case 29000:
      {
          const E *v = (const E*)mk(29);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); 
         break;
      }
      case 30000:
      {
          const E *v = (const E*)mk(30);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); 
         break;
      }
      case 31000:
      {
          const E *v = (const E*)mk(31);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); 
         break;
      }
      case 32000:
      {
          const E *v = (const E*)mk(32);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); 
         break;
      }
      case 33000:
      {
          const E *v = (const E*)mk(33);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); 
         break;
      }
      case 34000:
      {
          const E *v = (const E*)mk(34);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); 
         break;
      }
      case 35000:
      {
          const E *v = (const E*)mk(35);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); 
         break;
      }
      case 36000:
      {
          const E *v = (const E*)mk(36);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); 
         break;
      }
      case 37000:
      {
          const E *v = (const E*)mk(37);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); 
         break;
      }
      case 38000:
      {
          const E *v = (const E*)mk(38);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); 
         break;
      }
      case 39000:
      {
          const E *v = (const E*)mk(39);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); 
         break;
      }
      case 40000:
      {
          const E *v = (const E*)mk(40);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); 
         break;
      }
      case 41000:
      {
          const E *v = (const E*)mk(41);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); 
         break;
      }
      case 42000:
      {
         if (c1) {  const E *v = (const E*)mk(42);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); }
         break;
      }
      case 43000:
      {
         if (c1) {  const E *v = (const E*)mk(43);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); }
         break;
      }
      case 44000:
      {
         if (c1) {  const E *v = (const E*)mk(44);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); }
         break;
      }
      case 45000:
      {
         if (c1) {  const E *v = (const E*)mk(45);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); }
         break;
      }
      case 46000:
      {
         if (c1) {  const E *v = (const E*)mk(46);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); }
         break;
      }
      case 47000:
      {
         if (c1) { if (c2) {  const E *v = (const E*)mk(47);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); }}
         break;
      }
      case 48000:
      {
         if (c1) { if (c2) {  const E *v = (const E*)mk(48);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); }}
         break;
      }
      case 49000:
      {
         if (c1) { if (c2) {  const E *v = (const E*)mk(49);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); }}
         break;
      }
      case 50000:
      {
         if (c1) { if (c2) {  const E *v = (const E*)mk(50);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); }}
         break;
      }
      case 51000:
      {
         if (c1) { if (c2) {  const E *v = (const E*)mk(51);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); }}
         break;
      }
      case 52000:
      {
         if (c1) { if (c2) { if (c3) {  const E *v = (const E*)mk(52);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); }}}
         break;
      }
      case 53000:
      {
         if (c1) { if (c2) { if (c3) {  const E *v = (const E*)mk(53);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); }}}
         break;
      }
      case 54000:
      {
         if (c1) { if (c2) { if (c3) {  const E *v = (const E*)mk(54);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); }}}
         break;
      }
      case 55000:
      {
         if (c1) { if (c2) { if (c3) {  const E *v = (const E*)mk(55);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); }}}
         break;
      }
      case 56000:
      {
         if (c1) { if (c2) { if (c3) {  const E *v = (const E*)mk(56);
         g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); g1(v->ids[0]); g1(v->ids[1]); g1(v->ids[2]); g1(v->ids[3]); g1(v->ids[4]); g1(v->ids[5]); g1(v->ids[6]); g1(v->ids[7]); }}}
         break;
      }
      default:
         return 0;
   }
   return 1;
}

struct E { int type; int a, b, c, d, e, f, g; int ids[8]; int count; };
struct M { virtual void post(void *); virtual int id(); virtual void add(void*); virtual void x(int); };
extern M *mgr; extern void g1(int); extern void g2(const E*); extern void *mk(int); extern void use(void*, int);
int __fastcall f(const E *event)
{
   switch (event->type)
   {
      case 1:
      {
         const E *ev = event;
         g1(ev->a); g1(ev->b); g1(ev->c); g1(ev->d); g1(ev->e); g1(ev->f); g1(ev->g);
         break;
      }
      case 2: {
         for (int i = 1; i < 4; i++)
         {
            void *mate = mk(i);
            mgr->add(mate); use(mate, i); use(mate, 2); mgr->post(mate);
         }
         break; }
      case 3:
      {
         const E *ev = event;
         for (int i = 0; i < ev->count; i++)
            g1(ev->ids[i]);
         break;
      }
      default:
         return 0;
   }
   return 1;
}

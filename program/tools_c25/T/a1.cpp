struct B { int h; int getHeight(); };
struct T { B* getBitmap(int); };
struct X { int x, y; };
extern void g(int); extern int h(int);
void __fastcall f1(T *t, X *e) { e->y = t->getBitmap(13)->getHeight(); }
void __fastcall f2(T *t, X *e) { g(1); e->y = t->getBitmap(13)->getHeight(); }
void __fastcall f3(T *t, X *e) { e->x = t->getBitmap(12)->getHeight(); e->y = t->getBitmap(13)->getHeight(); }

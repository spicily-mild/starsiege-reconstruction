int g1a[4]; int g1b=5; const char* s1="obj1";
int* f1_0(int i){ return i? &g1a[i&3] : (g1b? &g1b : (int*)s1); }
int* f1_1(int i){ return i? &g1a[i&3] : (g1b? &g1b : (int*)s1); }
int* f1_2(int i){ return i? &g1a[i&3] : (g1b? &g1b : (int*)s1); }
int* (*tab1[])(int)={f1_0,f1_1,f1_2};
#include <windows.h>
extern int* (*tab2[])(int);extern int* f3_0(int);extern int* f4_0(int);extern int* f5_0(int);
int PASCAL WinMain(HINSTANCE,HINSTANCE,LPSTR,int){return (int)tab1[0](1)+(int)tab2[1](2)+(int)f3_0(1)+(int)f4_0(1)+(int)f5_0(1);}

int g2a[4]; int g2b=5; const char* s2="obj2";
int* f2_0(int i){ return i? &g2a[i&3] : (g2b? &g2b : (int*)s2); }
int* f2_1(int i){ return i? &g2a[i&3] : (g2b? &g2b : (int*)s2); }
int* f2_2(int i){ return i? &g2a[i&3] : (g2b? &g2b : (int*)s2); }
int* f2_3(int i){ return i? &g2a[i&3] : (g2b? &g2b : (int*)s2); }
int* f2_4(int i){ return i? &g2a[i&3] : (g2b? &g2b : (int*)s2); }
int* f2_5(int i){ return i? &g2a[i&3] : (g2b? &g2b : (int*)s2); }
int* f2_6(int i){ return i? &g2a[i&3] : (g2b? &g2b : (int*)s2); }
int* f2_7(int i){ return i? &g2a[i&3] : (g2b? &g2b : (int*)s2); }
int* f2_8(int i){ return i? &g2a[i&3] : (g2b? &g2b : (int*)s2); }
int* (*tab2[])(int)={f2_0,f2_1,f2_2};

int g4a[4]; int g4b=5; const char* s4="obj4";
int* f4_0(int i){ return i? &g4a[i&3] : (g4b? &g4b : (int*)s4); }
int* f4_1(int i){ return i? &g4a[i&3] : (g4b? &g4b : (int*)s4); }
int* f4_2(int i){ return i? &g4a[i&3] : (g4b? &g4b : (int*)s4); }
int* f4_3(int i){ return i? &g4a[i&3] : (g4b? &g4b : (int*)s4); }
int* f4_4(int i){ return i? &g4a[i&3] : (g4b? &g4b : (int*)s4); }
int* f4_5(int i){ return i? &g4a[i&3] : (g4b? &g4b : (int*)s4); }
int* f4_6(int i){ return i? &g4a[i&3] : (g4b? &g4b : (int*)s4); }
int* f4_7(int i){ return i? &g4a[i&3] : (g4b? &g4b : (int*)s4); }
int* f4_8(int i){ return i? &g4a[i&3] : (g4b? &g4b : (int*)s4); }
int* f4_9(int i){ return i? &g4a[i&3] : (g4b? &g4b : (int*)s4); }
int* f4_10(int i){ return i? &g4a[i&3] : (g4b? &g4b : (int*)s4); }
int* f4_11(int i){ return i? &g4a[i&3] : (g4b? &g4b : (int*)s4); }
int* f4_12(int i){ return i? &g4a[i&3] : (g4b? &g4b : (int*)s4); }
int* (*tab4[])(int)={f4_0,f4_1,f4_2};

int g5a[4]; int g5b=5; const char* s5="obj5";
int* f5_0(int i){ return i? &g5a[i&3] : (g5b? &g5b : (int*)s5); }
int* f5_1(int i){ return i? &g5a[i&3] : (g5b? &g5b : (int*)s5); }
int* f5_2(int i){ return i? &g5a[i&3] : (g5b? &g5b : (int*)s5); }
int* f5_3(int i){ return i? &g5a[i&3] : (g5b? &g5b : (int*)s5); }
int* f5_4(int i){ return i? &g5a[i&3] : (g5b? &g5b : (int*)s5); }
int* f5_5(int i){ return i? &g5a[i&3] : (g5b? &g5b : (int*)s5); }
int* f5_6(int i){ return i? &g5a[i&3] : (g5b? &g5b : (int*)s5); }
int* (*tab5[])(int)={f5_0,f5_1,f5_2};

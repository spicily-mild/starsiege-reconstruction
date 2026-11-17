int g3a[4]; int g3b=5; const char* s3="obj3";
int* f3_0(int i){ return i? &g3a[i&3] : (g3b? &g3b : (int*)s3); }
int* f3_1(int i){ return i? &g3a[i&3] : (g3b? &g3b : (int*)s3); }
int* f3_2(int i){ return i? &g3a[i&3] : (g3b? &g3b : (int*)s3); }
int* f3_3(int i){ return i? &g3a[i&3] : (g3b? &g3b : (int*)s3); }
int* f3_4(int i){ return i? &g3a[i&3] : (g3b? &g3b : (int*)s3); }
int* (*tab3[])(int)={f3_0,f3_1,f3_2};

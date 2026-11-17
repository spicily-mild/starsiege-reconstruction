struct Shape { int w; virtual int area(); virtual ~Shape(); };
Shape *make_shape(int n);
int b_total(const char *s, int n);
extern int b_global;

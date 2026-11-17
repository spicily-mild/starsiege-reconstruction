#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "tbody.h"
int b_global = 41;
static int b_zero;
static const char b_fmt[] = "n=%d len=%d";
static char b_buf[64];
struct Sq : Shape { int area(); ~Sq(); };
int Shape::area() { return w; }
Shape::~Shape() {}
int Sq::area() { return w * w + b_global; }
Sq::~Sq() {}
struct Init { Init() { b_zero = lstrlen("init"); } };
static Init b_init;
Shape *make_shape(int n) { Sq *q = new Sq; q->w = n; return q; }
int b_total(const char *s, int n)
{
    wsprintf(b_buf, b_fmt, n, (int)strlen(s));
    return b_zero + (int)strlen(b_buf) + n;
}

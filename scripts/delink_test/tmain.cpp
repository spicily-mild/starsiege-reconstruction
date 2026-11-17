#include <windows.h>
#include <string.h>
#include "tbody.h"
int a_counter = 3;
static char a_msg[] = "from A";
extern "C" int WINAPI WinMain(HINSTANCE h, HINSTANCE p, LPSTR cmd, int show)
{
    Shape *s = make_shape(a_counter);
    int r = s->area() + b_total(a_msg, (int)strlen(a_msg));
    MessageBeep(r & 7);
    delete s;
    return r;
}

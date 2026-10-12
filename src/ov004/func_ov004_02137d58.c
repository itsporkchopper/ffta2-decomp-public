#include "types.h"

typedef struct { s8 a; s32 b; } P;

void func_ov004_02137d58(P *p, int i, int j)
{
    s8 ta = p[j].a;
    s8 tb = p[i].a;
    s32 tc = p[j].b;
    p[j].a = tb;
    p[j].b = p[i].b;
    p[i].a = ta;
    p[i].b = tc;
}

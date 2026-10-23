#include "types.h"

extern s32 data_02131644[];
extern void func_020dcfa0(void);
extern void func_020b1cfc(s32 a, s32 b, void *c, void *d);

void func_020dfd10(s32 a, s32 b)
{
    struct { s32 a; s32 b; s32 c; } t;

    if (data_02131644[10] != 0) return;
    t.b = a;
    t.c = b;
    func_020b1cfc(0, 0x80, func_020dcfa0, &t);
}

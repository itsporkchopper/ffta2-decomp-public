#include "types.h"
extern void *func_02064388(void *a, void *n);
extern void *func_02064358(void *a, void *n);
typedef struct { u8 p[0x10]; u8 f10; u8 f11; u16 f12; u16 f14; } O;
void func_02059b60(void *a, void *n, s32 f)
{
    void *(*fn)(void *, void *);
    O *o;
    if (f != 0) fn = func_02064388; else fn = func_02064358;
    o = fn(a, n);
    o->f10 = 1;
    o->f14 = 0;
    o->f12 = 1;
    o->f11 = 0;
}

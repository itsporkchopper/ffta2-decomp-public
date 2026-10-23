#include "types.h"
extern void *func_02064358(void *a, void *n);
typedef struct { u8 p[0x10]; u8 f10; u8 f11; u16 f12; u16 f14; } O;
void func_02059b98(void *a, void *n, u16 c)
{
    O *o;
    o = func_02064358(a, n);
    o->f10 = 0xd;
    o = func_02064358(a, n);
    o->f10 = 3;
    o->f14 = c;
    o = func_02064358(a, n);
    o->f10 = 0xd;
}

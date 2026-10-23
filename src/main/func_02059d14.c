#include "types.h"
extern void *func_02064358(void *a, void *n);
typedef struct { u8 p[0x10]; u8 f10; u8 f11; u16 f12; u8 f14; } O;
void func_02059d14(void *a, void *n, u8 c)
{
    O *o = func_02064358(a, n);
    o->f10 = 0xa;
    o->f14 = c;
}

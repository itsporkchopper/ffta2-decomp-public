#include "types.h"

typedef struct { u8 pad[0x18]; u16 h18; u8 pad2[0x23]; u8 b3d; u8 b3e; } P;

extern P *func_020b4e18(void *, s32);

void func_020c9ac4(void *a)
{
    P *p = func_020b4e18(a, 1);
    p->b3d = 0;
    p->b3e = 0;
    p->h18 = 0xff;
}

#include "types.h"

typedef struct { u8 pad[0xd]; u8 fd; u8 fe; u8 padf; u32 f10; u32 f14; } T;
typedef struct { u32 f0; u32 f4; T *f8; } S;

extern S *func_02099128(s32, s32, s32, s32);
extern void func_020992b4(void);
extern u32 *func_02093bec(void);

S *func_020991d4(s32 a)
{
    S *s;
    T *t;
    u32 *base;
    u32 v;
    s = func_02099128(0x60, (s32)func_020992b4, 0x83, 0);
    t = s->f8;
    base = func_02093bec();
    v = (u32)base + base[a];
    t->fe = 0xff;
    t->fd = 1;
    t->f10 = 0;
    t->f14 = v;
    return s;
}

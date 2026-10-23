#include "types.h"

typedef struct { u8 pad[0xd]; u8 fd; u8 fe; u8 padf; u32 f10; u32 f14; } T;
typedef struct { u32 f0; u32 f4; T *f8; } S;

extern S *func_02099128(s32, s32, s16, s32);
extern void func_020992b4(void);
extern s32 func_0209137c(s32);
extern void func_020913e0(s32, S *);

S *func_0209922c(T *a, s32 b, u8 c)
{
    s32 r5;
    S *s;
    u16 w;
    T *t;
    r5 = func_0209137c(c);
    if (r5 < 0) return 0;
    w = r5 + 0x84;
    s = func_02099128(0x60, (s32)func_020992b4, w, 0);
    t = s->f8;
    func_020913e0(r5, s);
    t->fe = c;
    t->fd = 1;
    t->f14 = a->f14;
    t->f10 = a->f10 + b;
    return s;
}

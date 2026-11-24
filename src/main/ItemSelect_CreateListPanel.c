#include "types.h"

typedef struct {
    u8 a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
} S;

typedef struct {
    S s;
    u32 x;
    S *p;
    u32 y;
} W;

extern s32 func_0210ba24();
extern s32 UiObj_Create(s32 a, s32 b, void *fn, void *c);

s32 ItemSelect_CreateListPanel(u8 a, u32 b, u32 c, u32 d, u32 e)
{
    W w;

    w.s.a = a;
    w.s.b = b;
    w.s.c = c;
    w.s.d = d;
    w.s.e = e;
    w.p = &w.s;
    return UiObj_Create(0, 0x1f0, func_0210ba24, &w.x);
}

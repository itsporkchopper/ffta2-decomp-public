#include "types.h"

typedef struct {
    u8 a;
    u32 b;
    u32 c;
} S;

typedef struct {
    S s;
    u32 x;
    S *p;
    u32 y;
} W;

extern s32 func_0210b2c0();
extern s32 UiObj_Create(s32 a, s32 b, void *fn, void *c);

s32 ItemSelect_CreateCategoryPanel(u8 a, u32 b, u32 c)
{
    W w;

    w.s.a = a;
    w.s.b = b;
    w.s.c = c;
    w.p = &w.s;
    return UiObj_Create(0, 0x1d4, func_0210b2c0, &w.x);
}

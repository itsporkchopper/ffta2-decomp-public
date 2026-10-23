#include "types.h"

typedef struct {
    u16 a;
    u32 b;
} S;

typedef struct {
    S s;
    u32 x;
    S *p;
    u32 y;
} W;

extern s32 func_0210beac();
extern s32 func_020b1cfc(s32 a, s32 b, void *fn, void *c);

s32 func_0210c00c(u16 a, u32 b)
{
    W w;

    w.s.a = a;
    w.s.b = b;
    w.p = &w.s;
    return func_020b1cfc(0, 0x88, func_0210beac, &w.x);
}

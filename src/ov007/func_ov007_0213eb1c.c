#include "types.h"

extern void func_020b1cfc(u32 a, u32 b, void *c, void *d);
extern s32 func_ov007_0213e9b8(u8 *a, u32 *b);

void func_ov007_0213eb1c(u32 a)
{
    struct { u32 a; u32 b; u32 *c; u32 d; } s;
    s.a = a;
    s.c = &s.a;
    func_020b1cfc(0, 0xc0, func_ov007_0213e9b8, &s.b);
}

#include "types.h"

extern void func_020b1cfc(u32 a, u32 b, void *c, void *d);
extern s32 func_ov007_0213f09c(u8 *a, u32 *b);

void func_ov007_0213f214(u16 a, u32 b, u32 c)
{
    struct { u16 a; u32 b; u32 c; u32 d; void *e; u32 f; } s;
    s.a = a;
    s.b = b;
    s.c = c;
    s.e = &s;
    func_020b1cfc(0, 0x88, func_ov007_0213f09c, &s.d);
}

#include "types.h"

extern void func_020b1cfc(u32 a, u32 b, void *c, void *d);
extern s32 func_ov007_0213ee54(u8 *a, u32 *b);

void func_ov007_0213ef98(u32 a)
{
    struct { u32 a; u32 b; u32 *c; u32 d; } s;
    s.a = a;
    s.c = &s.a;
    func_020b1cfc(0, 0x84, func_ov007_0213ee54, &s.b);
}

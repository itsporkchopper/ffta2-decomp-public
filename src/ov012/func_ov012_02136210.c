#include "types.h"

extern void func_020b1cfc(u32 a, u32 b, void *fn, void *c);
extern void func_ov012_02135f6c(void);

void func_ov012_02136210(u8 v, u32 a, u32 b)
{
    struct {
        u8 b;
        u8 pad[3];
        u32 f4;
        u32 f8;
        u32 fc;
        u8 *p;
        u32 f14;
    } s;
    s.b = v;
    s.f4 = a;
    s.f8 = b;
    s.p = &s.b;
    func_020b1cfc(0, 0xbc, func_ov012_02135f6c, &s.fc);
}

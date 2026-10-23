#include "types.h"
#pragma opt_propagation off
typedef struct { u32 f0, f4, f8, fc, f10, f14, f18, f1c; } E;
extern E data_0212e4e8[];
extern struct { u8 pad[0x28]; u32 f28; } data_0212e4b0;
extern u8 data_0211ca4c[];
extern s32 func_02084844();
extern s32 func_02084a98();
extern u32 func_0201d63c(void);
extern void func_02006be8();
extern u32 func_0201fce4();
extern u32 func_0201fea0(void);
extern u32 func_0201f134();
extern void func_0201ff60();
s32 func_02084af8(u32 a, s32 b, u32 c)
{
    u8 buf[0x20];
    E *t;
    E *e;
    s32 i;
    i = func_02084844((u16)(b * 1000));
    if (func_02084a98(b) != 0) return 0;
    t = data_0212e4e8;
    e = t + i;
    func_02006be8(buf, data_0211ca4c, func_0201d63c());
    e->f8 = func_0201fce4(data_0212e4b0.f28, buf, b, 1);
    e->fc = func_0201fea0();
    e->f10 = func_0201f134(a, e->fc, 1, c);
    t[i].f0 = a;
    func_0201ff60(e->f8, e->f10, e->fc);
    return 1;
}

#include "types.h"

extern struct { u8 pad0[0x14]; u32 f14; u8 pad1[0x7c]; u16 h94; u16 h96; } data_02132634;
extern struct { s16 a, b, c, d; } data_02132c14;
extern u8 data_0211e880[];
extern u8 data_0211e884[];
extern u32 Unit_GetProperty(u32 a, u32 b);
extern void func_02102d6c(void *p, s32 v, s32 a, s32 b, s32 c, s32 d, s32 e);

void func_0210f920(void)
{
    u16 v = Unit_GetProperty(data_02132634.f14, 9);
    if (data_02132634.h94 != v) {
        data_02132634.h94 = v;
        func_02102d6c(data_0211e880, v, data_02132c14.a, data_02132c14.b, 1, 0, 0);
    }
    v = Unit_GetProperty(data_02132634.f14, 0xc);
    if (data_02132634.h96 != v) {
        data_02132634.h96 = v;
        func_02102d6c(data_0211e884, v, data_02132c14.c, data_02132c14.d, 1, 0, 0);
    }
}

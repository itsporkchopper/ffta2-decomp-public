#include "types.h"

extern s32 data_0211b984;
extern struct { u32 mode; u32 p4; u32 p8; u32 pc; u32 addr; } data_0211e91c;
extern void func_02009164(s32, u32, u32, u32, u32, u32);
extern void func_02009430(u32, u32, u32);

void func_0200636c(u32 a, u32 b)
{
    u32 x = data_0211e91c.addr;
    if (data_0211b984 != -1) {
        func_02009164(data_0211b984, a, x + 0x20000, b, 0, 0);
    } else {
        func_02009430(a, x + 0x20000, b);
    }
}

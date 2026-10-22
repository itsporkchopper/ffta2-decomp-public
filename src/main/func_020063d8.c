#include "types.h"

extern s32 data_0211b984;
extern struct { u32 mode; u32 p4; u32 p8; u32 pc; u32 addr; } data_0211e91c;
extern void func_020091fc(s32);
extern void func_02003f94(u32);

void func_020063d8(void)
{
    if (data_0211b984 != -1) {
        func_020091fc(data_0211b984);
    }
    func_02003f94(data_0211e91c.mode);
    data_0211e91c.mode = 0;
    data_0211e91c.addr = 0;
}

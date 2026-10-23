#include "types.h"
extern struct { u32 f0; u32 f4; u32 f8; } data_02132ea8;
extern void func_02009594(void *, s32, s32);
extern u32 func_02086094(s32, s32);
void func_0211465c(void)
{
    u32 r;
    func_02009594(&data_02132ea8, 0, 0xc);
    data_02132ea8.f8 = 0x2000;
    r = func_02086094(3, 0x2000);
    data_02132ea8.f0 = r;
    data_02132ea8.f4 = r;
}

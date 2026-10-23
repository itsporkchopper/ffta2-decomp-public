#include "types.h"
extern struct { u32 f0; u32 f4; } data_021301f4;
extern u8 data_0211d324[];
extern void func_02009594(void *, s32, s32);
extern s32 func_0201d65c(void);
extern void func_02006be8(char *, void *, s32);
extern u32 func_0201fe38(char *);
extern u32 func_0201fea0(u32);
extern u32 func_02086094(s32, u32);
extern void func_0201ff60(u32, u32, u32);
void func_020a91d8(void)
{
    char buf[0x40];
    u32 n;
    func_02009594(&data_021301f4, 0, 8);
    func_02006be8(buf, data_0211d324, func_0201d65c());
    data_021301f4.f0 = func_0201fe38(buf);
    n = func_0201fea0(data_021301f4.f0);
    data_021301f4.f4 = func_02086094(5, n);
    func_0201ff60(data_021301f4.f0, data_021301f4.f4, n);
}

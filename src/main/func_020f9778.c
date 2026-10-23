#include "types.h"
extern struct { u32 p[5]; u32 f14; u32 f18; } data_02131bb8;
extern u32 data_0211e4b0;
extern void func_020f8edc(void);
extern void func_0201db30(u32, void *, u32, u32);
extern void func_020f9948(void);
extern void func_020883e4(u32, u32);
void func_020f9778(void)
{
    data_02131bb8.f18 = 1;
    data_02131bb8.f14 = 0;
    data_0211e4b0 = 3;
    func_0201db30(3, func_020f8edc, 0x4000, 0xae);
    func_020f9948();
    func_020883e4(2, 0);
    func_020883e4(3, 0);
}

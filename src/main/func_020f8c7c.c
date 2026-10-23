#include "types.h"
extern u16 data_02131bb8;
extern const u8 data_0211e4b4[];
extern void func_020a2a64(s32);
extern void func_020f9bec(const u8 *, s32);
void func_020f8c7c(void)
{
    u32 v;
    func_020a2a64(3);
    v = data_02131bb8;
    if (v == 0) return;
    func_020f9bec(data_0211e4b4 + (v - 0x152) * 0x19, 0);
}

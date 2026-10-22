#include "types.h"
extern s32 data_0211b984;
extern void func_02009034(s32 h, u32 a, u32 b, u32 c);
extern void func_020093e0(u32 a, u32 b, u32 c);
extern u32 func_020046d0(void);
void func_02005700(u32 a, u32 b, u32 c)
{
    u32 base = func_020046d0();
    if (data_0211b984 != -1 && c > 0x1c) {
        func_02009034(data_0211b984, a, base + b, c);
        return;
    }
    func_020093e0(a, base + b, c);
}

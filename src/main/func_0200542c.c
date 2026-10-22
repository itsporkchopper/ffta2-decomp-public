#include "types.h"
extern s32 data_0211b984;
extern void func_02009034(s32 h, u32 a, u32 b, u32 c);
extern void func_020093e0(u32 a, u32 b, u32 c);
void func_0200542c(u32 a, u32 b, u32 c)
{
    if (data_0211b984 != -1 && c > 0x1c) {
        func_02009034(data_0211b984, a, b + 0x5000600, c);
        return;
    }
    func_020093e0(a, b + 0x5000600, c);
}

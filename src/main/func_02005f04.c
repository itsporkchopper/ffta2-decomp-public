#include "types.h"
extern s32 data_0211b984;
extern void func_02009164(s32 h, u32 a, u32 b, u32 c, u32 d, u32 e);
extern void func_02009430(u32 a, u32 b, u32 c);
void func_02005f04(u32 a, u32 b, u32 c)
{
    if (data_0211b984 != -1) {
        func_02009164(data_0211b984, a, b + 0x68a0000, c, 0, 0);
        return;
    }
    func_02009430(a, b + 0x68a0000, c);
}

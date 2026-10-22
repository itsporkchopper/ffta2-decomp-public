#include "types.h"
extern s32 data_0211b984;
extern void func_02008f44(s32 h, u32 a, u32 b, u32 c);
extern void func_02009430(u32 a, u32 b, u32 c);
void func_02005588(u32 a, u32 b, u32 c)
{
    if (data_0211b984 != -1 && c > 0x30) {
        func_02008f44(data_0211b984, a, b + 0x6600000, c);
        return;
    }
    func_02009430(a, b + 0x6600000, c);
}

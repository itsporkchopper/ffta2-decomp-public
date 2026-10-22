#include "types.h"

extern s32 data_0211b984;
extern void func_02009034(s32, u32, u32, u32);
extern void func_020093e0(u32, u32, u32);

void func_0200537c(u32 src, u32 dst, u32 size)
{
    if (data_0211b984 != -1 && size > 0x1c) {
        func_02009034(data_0211b984, src, dst + 0x5000400, size);
        return;
    }
    func_020093e0(src, dst + 0x5000400, size);
}

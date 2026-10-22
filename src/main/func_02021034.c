#include "types.h"

extern s8 data_021277e5;
extern s32 func_02009eec(s32);
extern void func_02009b24(s32, s32, s32, s32);
extern u32 func_0200a0bc(u32);

void func_02021034(void)
{
    s32 i = 0;

    while (func_02009eec(i) != 0) {
    }
    func_02009b24(3, 0, 1, 0);
    func_0200a0bc(0);
    data_021277e5 = 0;
}

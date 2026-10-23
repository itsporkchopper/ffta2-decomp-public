#include "types.h"
extern s32 data_0211c9a8;
extern u8 data_0211c9a0[];
extern void func_020a18a4(s32, void *);
void func_02084560(void)
{
    if (data_0211c9a8 != -1) {
        func_020a18a4(9, data_0211c9a0 + 8);
    }
}

#include "types.h"

extern s32 data_02131644[];
extern void func_020dc7e8(void);
extern void UiObj_Create(s32 a, s32 b, void *c, void *d);

void func_020dfc04(void)
{
    if (data_02131644[13] != 0) return;
    UiObj_Create(0, 0x1a8, func_020dc7e8, 0);
}

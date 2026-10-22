#include "types.h"

extern u32 data_02127790;
extern u32 data_021277d0;

extern u32 func_0201f134(u32 a, s32 b, u32 c, s32 d);

void func_020207d0(void)
{
    data_02127790 = func_0201f134(1, 0x3480, 3, 0);
    data_021277d0 = func_0201f134(1, 0x4c, 3, 0);
}

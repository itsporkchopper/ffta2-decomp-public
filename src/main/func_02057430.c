#include "types.h"
extern u8 data_021299e8;
extern u8 data_021299f4[];
extern void func_02009594(void *p, s32 v, s32 n);
void func_02057430(void)
{
    data_021299e8 = 0;
    func_02009594(data_021299f4, 0, 0x18);
}

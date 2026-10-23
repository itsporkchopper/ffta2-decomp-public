#include "types.h"

extern u8 data_02130f98[];
extern void func_02009594(void *p, s32 v, s32 n);

void func_020b4cec(void)
{
    func_02009594(data_02130f98, 0, 0x30);
}

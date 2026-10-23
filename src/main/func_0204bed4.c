#include "types.h"

extern u8 data_021299d0[];
extern void func_02009594(void *p, s32 v, s32 n);
extern void func_0204b738(void);

void func_0204bed4(void)
{
    func_02009594(data_021299d0, 0, 12);
    func_0204b738();
}

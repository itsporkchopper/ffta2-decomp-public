#include "types.h"

extern u8 data_021299d0[];
extern void func_0204be40(void);
extern void func_0204be6c(void);
extern void func_02009594(void *p, s32 v, s32 n);

void func_0204beb0(void)
{
    func_0204be40();
    func_0204be6c();
    func_02009594(data_021299d0, 0, 12);
}

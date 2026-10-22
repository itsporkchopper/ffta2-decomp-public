#include "types.h"

extern s32 data_02125fd0;
extern s8 data_02126194;
extern u32 func_02008b2c(void);
extern void func_02008b40(u32 s);
extern void func_0201f670(u32 a);
extern void func_020208d8(void);

void func_0201e1b8(void)
{
    u32 s = func_02008b2c();
    data_02125fd0++;
    if (data_02126194 == 1) {
        data_02126194 = 2;
        func_0201f670(2);
    } else {
        func_02008b40(s);
        func_020208d8();
    }
}

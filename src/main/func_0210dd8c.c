#include "types.h"

extern u32 data_021326e8[];
extern u32 SubBgChar_AllocBytes(u32 a, u32 b);

void func_0210dd8c(void)
{
    s32 i;
    i = 0;
    goto c;
b:
    data_021326e8[i] = SubBgChar_AllocBytes(i == 6 ? 1 : 3, 0x80);
    i++;
c:
    if (i < 7) goto b;
}

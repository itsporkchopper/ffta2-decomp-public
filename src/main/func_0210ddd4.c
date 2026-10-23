#include "types.h"

extern u32 data_021326e8[];
extern void func_020a2190(u32 a, u32 b);

void func_0210ddd4(void)
{
    s32 i;
    i = 0;
    goto c;
b:
    func_020a2190(i == 6 ? 1 : 3, data_021326e8[i]);
    data_021326e8[i] = -1;
    i++;
c:
    if (i < 7) goto b;
}

#include "types.h"

extern void func_ov003_02138864(u32 i);

void func_ov003_02138ea8(void)
{
    s32 i = 0;
    goto test;
body:
    func_ov003_02138864(i);
    i++;
test:
    if (i < 16) goto body;
}

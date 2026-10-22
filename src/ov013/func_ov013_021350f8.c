#include "types.h"

extern u32 data_ov013_0213d200;
extern void func_ov013_02134a04(s32 a);

s32 func_ov013_021350f8(void)
{
    if (data_ov013_0213d200 != 2) return 0;
    func_ov013_02134a04(3);
    return 1;
}

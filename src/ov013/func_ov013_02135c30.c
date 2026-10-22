#include "types.h"

extern s32 func_ov013_02137fd4(void *a, void *b, u32 c);
extern u8 data_ov013_0213dc40[];
extern u8 data_ov013_0213da40[];

s32 func_ov013_02135c30(u32 a)
{
    return func_ov013_02137fd4(data_ov013_0213dc40, data_ov013_0213da40, a);
}

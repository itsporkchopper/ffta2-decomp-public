#include "types.h"

extern u32 data_ov013_0213d200;
extern s32 data_ov013_0213e574;

void func_ov013_02134a14(s32 a)
{
    if (data_ov013_0213d200 - 9 > 1) {
        data_ov013_0213e574 = a;
    }
}

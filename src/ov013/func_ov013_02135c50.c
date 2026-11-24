#include "types.h"

extern s32 func_ov013_02137774(void *a, s32 b, void *c);
extern void WH_SetError(s32 a);
extern u8 data_ov013_0213dc40[];
extern u8 data_ov013_0213da40[];

s32 func_ov013_02135c50(s32 a)
{
    s32 r = func_ov013_02137774(data_ov013_0213dc40, a, data_ov013_0213da40);
    if (r == 7) return 1;
    if (r == 5) {
        WH_SetError(r);
        return 0;
    }
    if (r == 0) return 1;
    WH_SetError(r);
    return 0;
}

#include "types.h"

extern u8 data_ov013_0213d220[];
extern void WH_SetError(s32 a);
extern s32 func_ov013_02138074(void *a);
extern s32 func_ov013_02134dd4(void);
extern void WirelessManager_Reset(void);

s32 func_ov013_02134d94(void)
{
    s32 r = func_ov013_02138074(data_ov013_0213d220);
    if (r != 0) {
        WH_SetError(r);
        return 0;
    }
    if (func_ov013_02134dd4() != 0) return 1;
    WirelessManager_Reset();
    return 0;
}

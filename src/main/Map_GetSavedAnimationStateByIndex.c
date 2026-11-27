#include "types.h"
extern u8 *SaveData_GetSecondaryBlockThunk(void);
u32 *Map_GetSavedAnimationStateByIndex(s32 i) {
    u32 *p = (u32 *)(SaveData_GetSecondaryBlockThunk() + 0x14d0);
    if (i < 0) i = 0;
    else if (i > 0x3f) i = 0x3f;
    return p + i;
}

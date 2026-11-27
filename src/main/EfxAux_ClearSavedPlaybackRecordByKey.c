#include "types.h"
extern u8 *SaveData_GetSecondaryBlockThunk(void);
extern void MI_CpuFill8(void *, u32, u32);
void EfxAux_ClearSavedPlaybackRecordByKey(u32 a) {
    u8 *p = SaveData_GetSecondaryBlockThunk() + 0x133c;
    s32 i = 0;
    goto cond;
body:
    if (a == *p) {
        MI_CpuFill8(p, 0, 8);
        return;
    }
    i++;
    p += 8;
cond:
    if (i < 10) goto body;
}

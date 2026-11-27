#include "types.h"
extern u8 *SaveData_GetSecondaryBlockThunk(void);
extern void MI_CpuFill8(void *, u32, u32);
void SaveData_ClearTileFlagGridUnlessPreserved(s32 a) {
    u8 *p = SaveData_GetSecondaryBlockThunk();
    if (a != 0) return;
    MI_CpuFill8(p + 0x13c4, 0, 0x108);
}

#include "save_data.h"
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern void MI_CpuFill8(void *, u32, u32);
void SaveData_ClearTileFlagGridUnlessPreserved(s32 preserved) {
    SaveSecondaryBlock *secondarySaveBlock = SaveData_GetSecondaryBlockThunk();
    if (preserved != 0) return;
    MI_CpuFill8(&secondarySaveBlock->tileFlagGrid, 0, 0x108);
}

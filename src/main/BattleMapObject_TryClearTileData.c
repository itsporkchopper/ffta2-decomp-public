#include "save_data.h"

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);

void BattleMapObject_TryClearTileData(void *tileData)
{
    if (SaveData_GetSecondaryBlockThunk()->controlFlags.preserveSavedState) return;
    if (tileData == 0) return;
    MI_CpuFill8(tileData, 0, 4);
}

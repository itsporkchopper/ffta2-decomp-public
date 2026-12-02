#include "save_data.h"
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern void MI_CpuFill8(void *, u32, u32);
void Unit_ResetSavedBattleSlotDirectionStorage(void) {
    MI_CpuFill8(SaveData_GetSecondaryBlockThunk()->battleSlotDirections, 0, 0x14);
}

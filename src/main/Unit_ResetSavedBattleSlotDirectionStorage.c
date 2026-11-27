#include "types.h"
extern u8 *SaveData_GetSecondaryBlockThunk(void);
extern void MI_CpuFill8(void *, u32, u32);
void Unit_ResetSavedBattleSlotDirectionStorage(void) {
    MI_CpuFill8(SaveData_GetSecondaryBlockThunk() + 0x15d8, 0, 0x14);
}

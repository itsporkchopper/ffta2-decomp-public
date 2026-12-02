#include "save_data.h"
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
void Unit_SetSavedBattleSlotDirection(u32 battleSlotIndex, u8 direction) {
    u8 *directions = SaveData_GetSecondaryBlockThunk()->battleSlotDirections;
    if (battleSlotIndex >= 0x12) battleSlotIndex = 0x11;
    directions[battleSlotIndex] = direction;
}

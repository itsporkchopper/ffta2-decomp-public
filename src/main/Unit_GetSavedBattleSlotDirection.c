#include "save_data.h"
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
u8 Unit_GetSavedBattleSlotDirection(u32 battleSlotIndex)
{
    u8 *directions = SaveData_GetSecondaryBlockThunk()->battleSlotDirections;
    if (battleSlotIndex >= 0x12) battleSlotIndex = 0x11;
    return directions[battleSlotIndex];
}

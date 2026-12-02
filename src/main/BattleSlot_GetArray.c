#include "save_data.h"
extern SaveSecondaryBlock *SaveData_GetSecondaryBlock(void);
u8 *BattleSlot_GetArray(void) {
    return (u8 *)SaveData_GetSecondaryBlock()->battleSlots;
}

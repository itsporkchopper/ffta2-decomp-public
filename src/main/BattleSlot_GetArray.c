#include "types.h"
extern u8 *SaveData_GetSecondaryBlock(void);
u8 *BattleSlot_GetArray(void) {
    return SaveData_GetSecondaryBlock() + 0x4;
}

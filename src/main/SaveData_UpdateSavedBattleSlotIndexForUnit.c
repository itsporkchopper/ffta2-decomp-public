#include "save_data.h"
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern BattleSlot *BattleSlot_GetArray(void);
extern u8 *BattleSlot_GetProperty(BattleSlot *battleSlot, u32 propertyId);
void SaveData_UpdateSavedBattleSlotIndexForUnit(u8 *unit) {
    SaveSecondaryBlock *secondarySaveBlock = SaveData_GetSecondaryBlockThunk();
    BattleSlot *battleSlot = BattleSlot_GetArray();
    s32 i;
    if (unit == 0) return;
    i = 0;
    goto cond;
body:
    if (BattleSlot_GetProperty(battleSlot, 0x4a) == unit) secondarySaveBlock->controlFlags.savedBattleSlotIndex = i;
    i++;
    battleSlot++;
cond:
    if (i < 0x12) goto body;
}

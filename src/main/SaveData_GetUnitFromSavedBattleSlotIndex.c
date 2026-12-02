#include "save_data.h"
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern BattleSlot *BattleSlot_GetArray(void);
extern u32 BattleSlot_GetProperty(BattleSlot *battleSlot, u32 propertyId);
u32 SaveData_GetUnitFromSavedBattleSlotIndex(void) {
    SaveSecondaryBlock *secondarySaveBlock = SaveData_GetSecondaryBlockThunk();
    return BattleSlot_GetProperty(BattleSlot_GetArray() + secondarySaveBlock->controlFlags.savedBattleSlotIndex, 0x4a);
}

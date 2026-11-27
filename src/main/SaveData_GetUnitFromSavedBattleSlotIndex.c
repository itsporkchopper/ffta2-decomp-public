#include "types.h"
typedef struct { u32 idx : 8; } S;
extern S *SaveData_GetSecondaryBlockThunk(void);
extern u8 *BattleSlot_GetArray(void);
extern u32 BattleSlot_GetProperty(u8 *o, u32 k);
u32 SaveData_GetUnitFromSavedBattleSlotIndex(void) {
    S *a = SaveData_GetSecondaryBlockThunk();
    return BattleSlot_GetProperty(BattleSlot_GetArray() + a->idx * 0x48, 0x4a);
}

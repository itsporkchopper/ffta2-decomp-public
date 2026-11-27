#include "types.h"
extern u8 *SaveData_GetSecondaryBlockThunk(void);
extern u8 *BattleSlot_GetArray(void);
extern u8 *BattleSlot_GetProperty(u8 *o, u32 k);
typedef struct { u32 idx : 8; } S;
void SaveData_UpdateSavedBattleSlotIndexForUnit(u8 *a) {
    S *s = (S *)SaveData_GetSecondaryBlockThunk();
    u8 *p = BattleSlot_GetArray();
    s32 i;
    if (a == 0) return;
    i = 0;
    goto cond;
body:
    if (BattleSlot_GetProperty(p, 0x4a) == a) s->idx = i;
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
}

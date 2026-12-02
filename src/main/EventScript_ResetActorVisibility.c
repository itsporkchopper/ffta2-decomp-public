#include "battle_slot.h"

extern BattleSlot *BattleSlot_GetArray(void);
extern s32 BattleSlot_GetProperty(BattleSlot *battleSlot, s32 propertyId);
extern s32 Unit_GetProperty(s32 unit, s32 propertyId);
extern s32 Unit_TestFlagSafe(s32 unit, s32 flagIndex);
extern s32 BitArray_Test(s32 bitArray, s32 bitIndex);
extern void BitArray_Set(s32 bitArray, s32 bitIndex, s32 bitValue);
extern void UnitActorManager_ShowAllActorsOpaque(void);

static inline s32 z(s32 unit) { return Unit_GetProperty(unit, 6) == 0; }

void EventScript_ResetActorVisibility(void)
{
    BattleSlot *battleSlot;
    s32 r;
    s32 i;
    

    battleSlot = BattleSlot_GetArray();
    i = 0;
    goto cond;
body:
    r = BattleSlot_GetProperty(battleSlot, 0x4a);
    if (z(r) != 0) goto next;
    if (Unit_TestFlagSafe(r, 1) != 0) goto next;
    r = Unit_GetProperty(r, 0x27);
    if (r != 0) {
        if (BitArray_Test(r, 0xe) != 0) {
            BitArray_Set(r, 0xe, 0);
        }
    }
next:
    i++;
    battleSlot++;
cond:
    if (i < 0x12) goto body;
    UnitActorManager_ShowAllActorsOpaque();
}

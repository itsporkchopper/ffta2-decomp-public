#include "battle_slot.h"

extern BattleSlot *BattleSlot_GetArray(void);
extern u32 BattleSlot_GetProperty(void *battleSlot, s32 propertyId);
extern u32 Unit_GetProperty(void *unit, s32 propertyId);

static inline BOOL isz(void *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

BattleSlot *BattleSlot_FindByUnitSelector(s32 selector)
{
    BattleSlot *battleSlot = BattleSlot_GetArray();
    void *unit;
    s32 i;

    if (selector < 0xc0 || selector > 0xd1) {
        return battleSlot;
    }
    i = 0;
    goto cond;
body:
    unit = (void *)BattleSlot_GetProperty(battleSlot, 0x4a);
    if (!isz(unit)) {
        if (selector == Unit_GetProperty(unit, 3)) {
            return battleSlot;
        }
    }
    i++;
    battleSlot++;
cond:
    if (i < 0x12) goto body;
    return 0;
}

#include "battle_slot.h"

extern BattleSlot *BattleSlot_GetArray(void);
extern u32 BattleSlot_GetProperty(void *battleSlot, s32 propertyId);
extern u32 Unit_GetProperty(void *unit, s32 propertyId);

static inline BOOL isz(void *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

BattleSlot *BattleSlot_FindByUnitTemplate(s32 templateId)
{
    BattleSlot *battleSlot = BattleSlot_GetArray();
    void *unit;
    s32 i;

    if (templateId <= 0 || templateId > 0x71) {
        return battleSlot;
    }
    i = 0;
    goto cond;
body:
    unit = (void *)BattleSlot_GetProperty(battleSlot, 0x4a);
    if (!isz(unit)) {
        if (templateId == Unit_GetProperty(unit, 4)) {
            return battleSlot;
        }
    }
    i++;
    battleSlot++;
cond:
    if (i < 0x12) goto body;
    return 0;
}

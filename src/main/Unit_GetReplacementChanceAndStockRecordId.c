#include "types.h"

extern u32 Unit_GetProperty(void *, s32);
extern u32 BattleSlot_GetProperty(void *, s32);

static inline BOOL z6(void *unit) { return Unit_GetProperty(unit, 6) == 0; }
static inline BOOL t20(void *unit) { return (Unit_GetProperty(unit, 8) & 0x20) != 0; }
static inline BOOL t1000(void *unit) { return (Unit_GetProperty(unit, 8) & 0x1000) != 0; }

void Unit_GetReplacementChanceAndStockRecordId(void *unit, u8 *replacementChanceOut, u8 *replacementStockRecordIdOut)
{
    s32 requiredUnitFlagsSet;
    void *battleSlot;
    if (z6(unit)) return;
    requiredUnitFlagsSet = 0;
    if (t20(unit)) {
        if (t1000(unit)) requiredUnitFlagsSet = 1;
    }
    if (requiredUnitFlagsSet == 0) return;
    battleSlot = (void *)Unit_GetProperty(unit, 1);
    if (battleSlot == 0) return;
    if (replacementChanceOut != 0) {
        *replacementChanceOut = BattleSlot_GetProperty(battleSlot, 0x36);
    }
    if (replacementStockRecordIdOut == 0) return;
    *replacementStockRecordIdOut = BattleSlot_GetProperty(battleSlot, 0x37);
}

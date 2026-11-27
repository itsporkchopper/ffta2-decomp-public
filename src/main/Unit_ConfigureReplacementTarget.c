#include "types.h"

typedef struct { u8 pad[4]; u16 pendingSaveFlagId; u8 pad2[7]; u8 replacementChance; u8 replacementStockRecordId; } BattleSlotReplacementTargetAccessView;
extern u32 Unit_GetProperty(void *, s32);
extern void Unit_MarkAdjacentTileFlagCodes(void *);

static inline BOOL z6(void *unit) { return Unit_GetProperty(unit, 6) == 0; }
static inline BOOL t20(void *unit) { return (Unit_GetProperty(unit, 8) & 0x20) != 0; }
static inline BOOL t1000(void *unit) { return (Unit_GetProperty(unit, 8) & 0x1000) != 0; }

void Unit_ConfigureReplacementTarget(void *unit, u32 replacementChance, u32 replacementStockRecordId, u32 pendingSaveFlagId)
{
    s32 requiredUnitFlagsSet;
    BattleSlotReplacementTargetAccessView *battleSlot;
    if (z6(unit)) return;
    requiredUnitFlagsSet = 0;
    if (t20(unit)) {
        if (t1000(unit)) requiredUnitFlagsSet = 1;
    }
    if (requiredUnitFlagsSet == 0) return;
    battleSlot = (BattleSlotReplacementTargetAccessView *)Unit_GetProperty(unit, 1);
    if (battleSlot == 0) return;
    battleSlot->replacementChance = replacementChance;
    battleSlot->replacementStockRecordId = replacementStockRecordId;
    battleSlot->pendingSaveFlagId = pendingSaveFlagId;
    Unit_MarkAdjacentTileFlagCodes(unit);
}

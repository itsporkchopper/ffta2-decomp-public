#include "types.h"

typedef struct {
    u8 templateId, unitType, secondaryAbilityGroupId, growthAdvanceCount;
    u8 pad4[10];
    u16 unitFlags;
    u8 pad10[12];
    u8 tileX, tileY, direction, creationMode, assignedSelector;
    u8 pad21[3];
} ReplacementUnitPlacementConfigView;

typedef struct {
    u8 pad[4];
    u16 f4;
    u16 f6;
    u8 assignedSelector;
    u8 pad9[15];
    u16 aiProgramIndex;
} R;

extern void MI_CpuFill8(void *, s32, s32);
extern s32 Unit_GetProperty(void *, s32);
extern u8 Unit_AdjustGeneratedGrowthStage(u8, u16);
extern void *Battle_FindUnitAtTile(u8, u8);
extern void *Unit_FindOrCreateAndPlaceFromConfig(ReplacementUnitPlacementConfigView *);
extern void Unit_AssignNumber(void *);
extern void Unit_LearnPrimaryAbilities(void *, s32);

static inline BOOL bit(void *unit, u32 flagMask)
{
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}

void *Unit_CreateGeneratedReplacementAtTile(void *unit, u8 tileX, u8 tileY, u8 direction)
{
    ReplacementUnitPlacementConfigView placementConfig;
    void *replacementUnit;
    R *replacementBattleSlot;
    s32 transferAssignedSelector;
    MI_CpuFill8(&placementConfig, 0, 0x24);
    placementConfig.tileX = tileX;
    placementConfig.tileY = tileY;
    placementConfig.unitType = 0x80;
    placementConfig.direction = direction;
    placementConfig.unitFlags = 1;
    placementConfig.creationMode = 1;
    placementConfig.assignedSelector = 0;
    placementConfig.growthAdvanceCount = Unit_GetProperty(unit, 0xe);
    placementConfig.growthAdvanceCount = Unit_AdjustGeneratedGrowthStage(placementConfig.growthAdvanceCount, placementConfig.unitFlags);
    unit = Battle_FindUnitAtTile(tileX, tileY);
    transferAssignedSelector = 0;
    if (bit(unit, 0x20)) {
        if (bit(unit, 0x1000)) transferAssignedSelector = 1;
    }
    if (transferAssignedSelector != 0) {
        Unit_GetProperty(unit, 1);
        placementConfig.assignedSelector = ((R *)unit)->assignedSelector;
        ((R *)unit)->assignedSelector = 0;
    }
    replacementUnit = Unit_FindOrCreateAndPlaceFromConfig(&placementConfig);
    Unit_AssignNumber(replacementUnit);
    Unit_LearnPrimaryAbilities(replacementUnit, 0);
    replacementBattleSlot = (R *)Unit_GetProperty(replacementUnit, 1);
    replacementBattleSlot->f4 = Unit_GetProperty(replacementUnit, 0x1d);
    replacementBattleSlot->f6 = 0;
    replacementBattleSlot->aiProgramIndex = 0xff;
    return replacementUnit;
}

#include "battle_context.h"

typedef struct { u8 b0, b1, packedTile, unitType, replacementChance, replacementStockRecordId, pendingSaveFlagIdLow, pendingSaveFlagIdHigh, assignedSelector; } CompactUnitPlacementCommand;
typedef struct {
    u8 templateId, unitType, b2, growthStage;
    u8 pad[0xa];
    u16 unitFlags;
    u8 pad2[0xc];
    u8 tileX, tileY, direction, creationMode, assignedSelector;
    u8 pad3[3];
} UnitPlacementConfigRequestView;
extern void MI_CpuFill8(void *, s32, s32);
extern u8 UnitRoster_CalculateBiasedGrowthAverage(u16);
extern void *Unit_FindOrCreateAndPlaceFromConfig(UnitPlacementConfigRequestView *);
extern BattleContext *Battle_GetContext(void);
extern void UnitActor_GetOrCreateDefault(u8 *, void *);
extern void Unit_ConfigureReplacementTarget(void *, s32, s32, s32);

s32 EventScript_PlaceUnitFromCompactCommand(CompactUnitPlacementCommand *cmd, s32 hasAssignedSelectorByte)
{
    UnitPlacementConfigRequestView placementConfig;
    u16 pendingSaveFlagId = cmd->pendingSaveFlagIdLow | (cmd->pendingSaveFlagIdHigh << 8);
    void *unit;
    MI_CpuFill8(&placementConfig, 0, 0x24);
    placementConfig.unitType = cmd->unitType;
    placementConfig.tileX = cmd->packedTile & 0xf;
    placementConfig.tileY = (cmd->packedTile >> 4) & 0xf;
    placementConfig.unitFlags |= 0x20;
    placementConfig.unitFlags |= 0x1000;
    placementConfig.direction = 0;
    placementConfig.creationMode = 4;
    placementConfig.assignedSelector = 0;
    placementConfig.growthStage = UnitRoster_CalculateBiasedGrowthAverage(placementConfig.unitFlags);
    if (hasAssignedSelectorByte != 0) {
        placementConfig.assignedSelector = cmd->assignedSelector;
    }
    unit = Unit_FindOrCreateAndPlaceFromConfig(&placementConfig);
    if (unit == 0) {
        return 0;
    }
    UnitActor_GetOrCreateDefault((u8 *)&Battle_GetContext()->actorManager, unit);
    Unit_ConfigureReplacementTarget(unit, cmd->replacementChance, cmd->replacementStockRecordId, pendingSaveFlagId);
    return 1;
}

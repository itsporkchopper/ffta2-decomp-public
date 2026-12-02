#include "event_script_context.h"
#include "battle_context.h"
typedef struct {
    u8 templateId, unitType, b2, growthStage;
    u8 pad4[0xa];
    u16 unitFlags;
    u8 pad10[0xc];
    u8 tileX, tileY, direction, creationMode;
    u8 assignedSelector;
    u8 pad21[3];
} UnitPlacementConfigRequestView;
extern void MI_CpuFill8(void *destination, s32 fillValue, u32 byteCount);
extern u32 UnitRoster_CalculateBiasedGrowthAverage(u32 flags);
extern u32 Unit_AdjustGeneratedGrowthStage(u32 growthStage, u32 flags);
extern s32 Unit_FindOrCreateAndPlaceFromConfig(UnitPlacementConfigRequestView *placementRequest);
extern BattleContext *Battle_GetContext(void);
extern void UnitActor_GetOrCreateDefault(u8 *actorManager, s32 unit);
extern s32 Battle_AreResourceAndActorQueuesEmpty(void);
s32 EventScript_OpCreateAndPlaceUnit(EventScriptContext *opcodeContext, u8 *command)
{
    UnitPlacementConfigRequestView placementRequest;
    s32 unit;
    u32 skipQueueWait;
    MI_CpuFill8(&placementRequest, 0, 0x24);
    placementRequest.templateId = command[2];
    placementRequest.unitType = command[5];
    placementRequest.tileX = command[3] & 0xf;
    placementRequest.tileY = (command[3] >> 4) & 0xf;
    placementRequest.direction = command[4] & 0xf;
    placementRequest.creationMode = (command[4] >> 4) & 7;
    placementRequest.assignedSelector = command[6];
    skipQueueWait = (command[4] >> 7) & 1;
    switch (placementRequest.creationMode) {
    case 1: placementRequest.unitFlags |= 1; break;
    case 2: placementRequest.unitFlags |= 4; break;
    case 4: placementRequest.unitFlags |= 0x20; break;
    }
    placementRequest.growthStage = UnitRoster_CalculateBiasedGrowthAverage(placementRequest.unitFlags);
    placementRequest.growthStage = Unit_AdjustGeneratedGrowthStage(placementRequest.growthStage, placementRequest.unitFlags);
    unit = Unit_FindOrCreateAndPlaceFromConfig(&placementRequest);
    if (unit == 0) return 0x10;
    UnitActor_GetOrCreateDefault((u8 *)&Battle_GetContext()->actorManager, unit);
    if (skipQueueWait != 0) return 0x10;
    opcodeContext->waitPredicate = Battle_AreResourceAndActorQueuesEmpty;
    return 0x15;
}

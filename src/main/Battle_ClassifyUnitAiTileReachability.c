#include "battle_context.h"
#include "battle_action.h"
extern BattleContext *Battle_GetContext(void);
extern u32 UnitActor_FindByUnit(u32 actorManager, u32 unit);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern u32 BattleSlot_GetProperty(u32 battleSlot, u32 propertyId);
extern u32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern u32 Battle_IsActorTileAllowedBySearchAndObjects(u32 unitActor, u32 tileX, u32 tileY, u32 searchNodeValueLimit);

u32 Battle_ClassifyUnitAiTileReachability(UnitAiRuntime *aiContext, u32 tileX, u32 tileY)
{
    u32 actingUnitActor, searchNodeValueLimit;
    actingUnitActor = UnitActor_FindByUnit((u32)&Battle_GetContext()->actorManager, aiContext->actingUnit);
    searchNodeValueLimit = BattleSlot_GetProperty(Unit_GetProperty(aiContext->actingUnit, 1), 0x34);
    if (Battle_IsActorTileAllowedBySearchAndObjects(actingUnitActor, tileX, tileY, 0xff) == 0) return 3;
    if (Battle_IsActorTileAllowedBySearchAndObjects(actingUnitActor, tileX, tileY, (u16)searchNodeValueLimit) == 0) return 1;
    if (tileX == Unit_GetBattleSlotProperty(aiContext->actingUnit, 0x2e)) {
        if (tileY == Unit_GetBattleSlotProperty(aiContext->actingUnit, 0x2f)) return 2;
    }
    return 0;
}

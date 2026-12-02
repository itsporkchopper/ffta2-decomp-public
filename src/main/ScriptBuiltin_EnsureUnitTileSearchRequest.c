#include "battle_context.h"
#include "unit_actor.h"
#include "script_vm.h"
extern const char gScriptBuiltinEnsureUnitTileSearchRequestArgumentFormat[];
extern BattleContext *Battle_GetContext(void);
extern UnitActor *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern void Map_GetTileDimensions(u8 *widthTilesOut, u8 *heightTilesOut);
extern void *Battle_AllocateTileSearchRequest(u8 widthTiles, u8 heightTiles);
extern void Battle_InitializeTileSearchRequestFromUnit(void *request, s32 x);
extern u8 Unit_GetBattleSlotProperty(s32 unit, s32 propertyId);
extern void Battle_EnqueueTileSearchRequest(void *request);
s32 ScriptBuiltin_EnsureUnitTileSearchRequest(void *self, u32 functionId)
{
    s32 unit;
    u8 mapWidthTiles, mapHeightTiles;
    UnitActor *unitActor;
    ScriptVm_ReadArguments(self, gScriptBuiltinEnsureUnitTileSearchRequestArgumentFormat, &unit);
    unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (unitActor != 0) {
        if (unitActor->tileSearchRequest != 0) return 2;
        Map_GetTileDimensions(&mapWidthTiles, &mapHeightTiles);
        unitActor->tileSearchRequest = Battle_AllocateTileSearchRequest(mapWidthTiles, mapHeightTiles);
        Battle_InitializeTileSearchRequestFromUnit(unitActor->tileSearchRequest, unit);
        ((u8 *)unitActor->tileSearchRequest)[0x12] = Unit_GetBattleSlotProperty(unit, 0x2e);
        ((u8 *)unitActor->tileSearchRequest)[0x13] = Unit_GetBattleSlotProperty(unit, 0x2f);
        Battle_EnqueueTileSearchRequest(unitActor->tileSearchRequest);
    }
    return 2;
}

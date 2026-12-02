#include "battle_context.h"
#include "unit_actor.h"
#include "save_data.h"
#include "battle_action.h"
extern u32 UnitActor_GetUnit(UnitActor *unitActor);
extern s32 Unit_TestFlag(u32 unit, u32 flagIndex);
extern BattleContext *Battle_GetContext(void);
extern u32 BattleMapObject_FindFirstEntryAtTile(u32 mapObjectContext, u32 tileX, u32 tileY);
extern u32 BattleMapObject_FindNextEntryAtTile(u32 mapObjectEntry, u32 tileX, u32 tileY);
extern SaveMapObjectTileData *BattleMapObject_GetTileData(u32 mapObjectEntry);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern u32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern s32 Battle_IsTileSearchDestinationAllowed(u32 tileSearchRequest, u32 x, u32 y, u32 searchNodeValueLimit);
static inline BOOL flag(u32 unit, u32 propertyId) { return (Unit_GetProperty(unit, propertyId) & 1) != 0; }
#pragma opt_lifetimes off
#pragma opt_common_subs off
s32 Battle_IsActorTileAllowedBySearchAndObjects(UnitActor *unitActor, u32 tileX, u32 tileY, u32 searchNodeValueLimit)
{
    u32 y;
    u32 x;
    u32 mapObjectEntry;
    SaveMapObjectTileData *tileData;
    u32 unit;
    u32 tileSearchRequest;
    unit = UnitActor_GetUnit(unitActor);
    if (Unit_TestFlag(unit, 0x1d) == 0) {
        mapObjectEntry = BattleMapObject_FindFirstEntryAtTile((u32)Battle_GetContext()->mapObjectManager, (u8)tileX, (u8)tileY);
        x = (u8)tileX;
        y = (u8)tileY;
        goto cond;
    body:
        tileData = BattleMapObject_GetTileData(mapObjectEntry);
        if (flag(unit, 8)) {
            if (tileData->groupId == 2) return 0;
        } else {
            switch (tileData->groupId) {
            case 1: return 0;
            case 2: break;
            default: break;
            }
            if (tileData->auxPlaybackOverride) return 0;
        }
        mapObjectEntry = BattleMapObject_FindNextEntryAtTile(mapObjectEntry, x, y);
    cond:
        if (mapObjectEntry != 0) goto body;
    }
    tileSearchRequest = (u32)unitActor->tileSearchRequest;
    if (tileSearchRequest == 0) {
        if (tileX == Unit_GetBattleSlotProperty(unit, 0x2e) || tileY == Unit_GetBattleSlotProperty(unit, 0x2f)) return 1;
        return 0;
    }
    {
        UnitAiRuntime *battleCurrentUnitAiRuntime = gBattleCurrentUnitAiRuntime[0];
        if (battleCurrentUnitAiRuntime->actingUnit == unit && searchNodeValueLimit == 0) {
            return (battleCurrentUnitAiRuntime->sourceTileX == tileX && battleCurrentUnitAiRuntime->sourceTileY == tileY) ? 1 : 0;
        }
        return Battle_IsTileSearchDestinationAllowed(tileSearchRequest, tileX, tileY, searchNodeValueLimit);
    }
}

#include "pad.h"
#include "unit_actor.h"
#include "battle_context.h"
#include "script_vm.h"
extern const char gScriptBuiltinPreviewUnitMovementRangeArgumentFormat[];
extern BattleContext *Battle_GetContext(void);
extern void Battle_SetUnitSelectionEnabled(s32 enabled);
extern s32 MapCursor_GetMode(void);
extern void MapCursor_SetMode(s32 mode);
extern UnitActor *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern void Map_GetTileDimensions(u8 *widthTilesOut, u8 *heightTilesOut);
extern void *Battle_AllocateTileSearchRequest(u8 widthTiles, u8 heightTiles);
extern void Battle_InitializeTileSearchRequestFromUnit(void *request, s32 unit);
extern void Battle_EnqueueTileSearchRequest(void *request);
extern s32 Battle_IsTileSearchRequestQueued(void *request);
extern s32 Unit_GetBattleSlotProperty(s32 unit, s32 propertyId);
extern s32 Battle_GetUnitTileHighlightCode(s32 unit);
extern void Battle_HighlightTileSearchResults(void *tileSearchRequest, s32 highlightCode, s32 searchNodeValueLimit);
extern void UnitActorManager_SetPaletteTintMode(u8 *actorManager, s32 paletteTintMode);

extern void UnitActorManager_SetPaletteEffectsEnabled(u8 *actorManager, s32 enabled);
extern void Map_ClearAllTileHighlightCodes(void);
extern void Map_SetTileHighlightDrawingEnabled(s32 enabled);
extern void Mem_Free(void *ptr);
s32 ScriptBuiltin_PreviewUnitMovementRange(void *vm, u32 functionId)
{
    s32 unit;
    u8 mapWidthTiles, mapHeightTiles;
    u32 savedBattleFlags;
    s32 savedCursorMode;
    s32 id;
    UnitActor *unitActor;
    void *allocatedSearchRequest;
    void *tileSearchRequest;
    s32 t;
    ScriptVm_ReadArguments(vm, gScriptBuiltinPreviewUnitMovementRangeArgumentFormat, &unit);
    savedBattleFlags = Battle_GetContext()->battleFlags;
    Battle_SetUnitSelectionEnabled(0);
    savedCursorMode = MapCursor_GetMode();
    MapCursor_SetMode(3);
    id = unit;
    allocatedSearchRequest = 0;
    if (id != 0) {
        unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, id);
        if (unitActor != 0) {
            if (unitActor->tileSearchRequest == 0) {
                Map_GetTileDimensions(&mapWidthTiles, &mapHeightTiles);
                allocatedSearchRequest = Battle_AllocateTileSearchRequest(mapWidthTiles, mapHeightTiles);
                Battle_InitializeTileSearchRequestFromUnit(allocatedSearchRequest, unit);
                Battle_EnqueueTileSearchRequest(allocatedSearchRequest);
            }
            t = 1;
            tileSearchRequest = 0;
        w:
            if (Battle_IsTileSearchRequestQueued(tileSearchRequest) != 0) {
                Battle_GetContext()->task->yield(t);
                goto w;
            }
            if (allocatedSearchRequest != 0) tileSearchRequest = allocatedSearchRequest; else tileSearchRequest = unitActor->tileSearchRequest;
            t = Unit_GetBattleSlotProperty(unit, 0x34);
            Battle_HighlightTileSearchResults(tileSearchRequest, (u8)Battle_GetUnitTileHighlightCode(unit), (u16)t);
        }
    }
    UnitActorManager_SetPaletteTintMode((u8 *)&Battle_GetContext()->actorManager, 4);
    Battle_GetContext()->task->yield(1);
    t = 1;
w2:
    if (Pad_GetHeld() & 2) {
        Battle_GetContext()->task->yield(t);
        goto w2;
    }
    UnitActorManager_SetPaletteTintMode((u8 *)&Battle_GetContext()->actorManager, 0);
    UnitActorManager_SetPaletteEffectsEnabled((u8 *)&Battle_GetContext()->actorManager, 1);
    Map_ClearAllTileHighlightCodes();
    Map_SetTileHighlightDrawingEnabled(0);
    if (allocatedSearchRequest != 0) Mem_Free(allocatedSearchRequest);
    MapCursor_SetMode(savedCursorMode);
    Battle_GetContext()->battleFlags = savedBattleFlags;
    Battle_SetUnitSelectionEnabled((Battle_GetContext()->battleFlags & 1) != 0);
    return 2;
}

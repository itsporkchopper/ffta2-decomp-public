#include "battle_context.h"
#include "battle_action.h"
#include "save_data.h"
extern BattleActionResult *Battle_GetActionResultList(BattleActionList *);
extern BattleActionResult *Battle_GetNextActionResultNode(BattleActionList *, BattleActionResult *);
extern void BattleVisual_PlayUnitListEffectsAndClearFootprintObjects(BattleContext *, BattleActionResult *, BattleTask *);
extern void BattleVisual_RunActionListUnitEffects(BattleContext *, BattleActionResult *, u32);
extern void BattleVisual_RunActionPresentation(BattleContext *, BattleActionResult *);
extern u32 BattleMapObject_FindFirstEntryAtTile(void *, u32, u32);
extern SaveMapObjectTileData *BattleMapObject_UnlinkEntry(void *, u32);
extern void BattleMapObject_TryClearTileData(SaveMapObjectTileData *);
extern u32 Unit_GetProperty(u32, u32);
extern void *BattleMapObject_CreateOrReplaceTileEntry(void *mapObjectContext, u32 auxSelector, u32 tileX, u32 tileY, u32 isGroupTwo);
extern SaveMapObjectTileData *BattleMapObject_GetTileData(void *mapObjectEntry);
extern void UnitActorManager_ClearTextureUploadOnReuseSuppression(void *);
static inline BOOL bit(u32 unit)
{
    return (Unit_GetProperty(unit, 8) & 1) != 0;
}
void BattleVisual_RunActionListPresentations(BattleContext *battleContext, BattleActionList *actionList)
{
    SaveMapObjectTileData *tileData;
    BattleActionResult *actionResultNode = Battle_GetActionResultList(actionList);
    goto cond;
body:
    if (actionResultNode->actionPresentationMode == 2) goto A;
    if (actionResultNode->actionPresentationMode != 0xc) goto L2;
    BattleVisual_PlayUnitListEffectsAndClearFootprintObjects(battleContext, actionResultNode, battleContext->task);
    goto tail;
A:
    BattleVisual_RunActionListUnitEffects(battleContext, actionResultNode, 0);
    goto tail;
L2:
    if (actionResultNode->actionPresentationMode == 0xa) {
        BattleMapObject_TryClearTileData(BattleMapObject_UnlinkEntry(battleContext->mapObjectManager, BattleMapObject_FindFirstEntryAtTile(battleContext->mapObjectManager, actionResultNode->descriptor.targetTileX, actionResultNode->descriptor.targetTileY)));
    } else if (actionResultNode->actionPresentationMode == 0xb) {
        u32 isGroupTwo = bit(actionResultNode->actingUnit);
        void *mapObjectEntry = BattleMapObject_CreateOrReplaceTileEntry(battleContext->mapObjectManager, (u8)actionResultNode->replacementAbilityId, actionResultNode->descriptor.targetTileX, actionResultNode->descriptor.targetTileY, isGroupTwo);
        tileData = BattleMapObject_GetTileData(mapObjectEntry);
        tileData->auxPlaybackOverride = (bit(actionResultNode->actingUnit) == 0);
        tileData->unk_bits24 = (actionResultNode->replacementAbilityId & 0xff00) >> 8;
    }
    BattleVisual_RunActionPresentation(battleContext, actionResultNode);
tail:
    UnitActorManager_ClearTextureUploadOnReuseSuppression(&battleContext->actorManager);
    actionResultNode = Battle_GetNextActionResultNode(actionList, actionResultNode);
cond:
    if (actionResultNode != 0) goto body;
}

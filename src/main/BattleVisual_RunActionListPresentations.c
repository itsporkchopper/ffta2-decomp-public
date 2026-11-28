#include "types.h"
typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } BattleActionListYieldContextView;
typedef struct { u8 pad[0xc90c]; BattleActionListYieldContextView *yieldContext; } S;
typedef struct { u8 pad[0x10]; u8 tileX, tileY; u8 pad2[0x23]; u8 f35; u16 f36; u32 f38; } N;
typedef struct { u32 pad : 17; u32 fl : 1; u32 pad2 : 6; u32 hi : 8; } R;
extern N *Battle_GetActionResultList(void *);
extern N *Battle_GetNextActionResultNode(void *, N *);
extern void BattleVisual_PlayUnitListEffectsAndClearFootprintObjects(S *, N *, BattleActionListYieldContextView *);
extern void BattleVisual_RunActionListUnitEffects(S *, N *, u32);
extern void BattleVisual_RunActionPresentation(S *, N *);
extern u32 BattleMapObject_FindFirstEntryAtTile(void *, u32, u32);
extern u32 BattleMapObject_UnlinkEntry(void *, u32);
extern void BattleMapObject_TryClearTileData(u32);
extern u32 Unit_GetProperty(u32, u32);
extern void BattleMapObject_CreateOrReplaceTileEntry(void *, u32, u32, u32, u32);
extern R *BattleMapObject_GetTileData(void);
extern void UnitActorManager_ClearTextureUploadOnReuseSuppression(void *);
static inline BOOL bit(u32 unit)
{
    return (Unit_GetProperty(unit, 8) & 1) != 0;
}
void BattleVisual_RunActionListPresentations(S *battleContext, void *actionList)
{
    R *tileData;
    N *actionResultNode = Battle_GetActionResultList(actionList);
    goto cond;
body:
    if (actionResultNode->f35 == 2) goto A;
    if (actionResultNode->f35 != 0xc) goto L2;
    BattleVisual_PlayUnitListEffectsAndClearFootprintObjects(battleContext, actionResultNode, battleContext->yieldContext);
    goto tail;
A:
    BattleVisual_RunActionListUnitEffects(battleContext, actionResultNode, 0);
    goto tail;
L2:
    if (actionResultNode->f35 == 0xa) {
        BattleMapObject_TryClearTileData(BattleMapObject_UnlinkEntry((u8 *)battleContext + 0x328 + 0xc400, BattleMapObject_FindFirstEntryAtTile((u8 *)battleContext + 0x328 + 0xc400, actionResultNode->tileX, actionResultNode->tileY)));
    } else if (actionResultNode->f35 == 0xb) {
        u32 t = bit(actionResultNode->f38);
        BattleMapObject_CreateOrReplaceTileEntry((u8 *)battleContext + 0x328 + 0xc400, (u8)actionResultNode->f36, actionResultNode->tileX, actionResultNode->tileY, t);
        tileData = BattleMapObject_GetTileData();
        tileData->fl = (bit(actionResultNode->f38) == 0);
        tileData->hi = (actionResultNode->f36 & 0xff00) >> 8;
    }
    BattleVisual_RunActionPresentation(battleContext, actionResultNode);
tail:
    UnitActorManager_ClearTextureUploadOnReuseSuppression((u8 *)battleContext + 0x1b8 + 0x9c00);
    actionResultNode = Battle_GetNextActionResultNode(actionList, actionResultNode);
cond:
    if (actionResultNode != 0) goto body;
}

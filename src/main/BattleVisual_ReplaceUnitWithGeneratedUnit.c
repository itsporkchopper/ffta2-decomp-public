#include "battle_context.h"
typedef struct { u8 pad[0xc]; void (*cb)(s32); } C;
extern BattleContext *Battle_GetContext(void);
extern u32 UnitActor_FindByUnit(u8 *actorManager, u32 unit);
extern void UnitActor_GetBattleSlotPosition(u32 actor, u8 *tileXOut, u8 *tileYOut);
extern s32 Dir_FromDelta(s32 deltaX, s32 deltaY);
extern void UnitActor_QueueTurnByUnit(u32 unit, s32 facing, s32 delaySteps);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *actorManager, u32 unit);
extern void UnitActor_CopyDirectionAndPlacementToBattleSlot(u32 unit);
extern u32 Unit_CreateGeneratedReplacementAtTile(u32 unit, u32 tileX, u32 tileY, s32 direction);
extern void UnitActor_GetOrCreateDefault(u8 *actorManager, u32 unit);
extern void UnitActor_SetVisibleByUnit(u32 unit, s32 visible);
extern s32 MenuGraphics_GetUnitStripState(void);
extern s32 MenuGraphics_AppendUnitResourceLoad(u32 unit);
extern void BattleVisual_BeginPresentationContext(BattleContext *battleContext, s32 flag, C *yieldContext);
extern u32 BattleVisual_RequestUnitReplacementHideResource(void);
extern void Efx_WaitForHandleReadyOrAbsent(u32 effectHandle, C *yieldTask);
extern void EfxPool_CreateInstanceFromHandleThunk(u32 handle);
extern void EfxPool_StartSequenceWithUnitPropertyByte(u32 a, u32 b);
extern s32 BattleVisual_IsUnitReplacementSequenceActive(u32 handle);
extern void BattleVisual_RequestUnitReplacementEfxRelease(u32 handle);
extern void UnitActor_Release(u8 *actorManager, u32 actor);
extern void Unit_RemoveFromBattle(u32 unit);
extern void BattleVisual_EndPresentationContext(BattleContext *battleContext, C *yieldContext, s32 a, s32 b, s32 d);
u32 BattleVisual_ReplaceUnitWithGeneratedUnit(BattleContext *battleContext, C *presentationTask, u32 replacementTargetUnit, u32 generationSourceUnit)
{
    u8 replacementTargetTileX, replacementTargetTileY, generationSourceTileX, generationSourceTileY;
    u32 generatedReplacementAtTile;
    u32 t;
    t = UnitActor_FindByUnit((u8 *)&battleContext->actorManager, replacementTargetUnit);
    UnitActor_GetBattleSlotPosition(t, &replacementTargetTileX, &replacementTargetTileY);
    t = UnitActor_FindByUnit((u8 *)&battleContext->actorManager, generationSourceUnit);
    UnitActor_GetBattleSlotPosition(t, &generationSourceTileX, &generationSourceTileY);
    t = Dir_FromDelta((s8)(replacementTargetTileX - generationSourceTileX), (s8)(replacementTargetTileY - generationSourceTileY));
    UnitActor_QueueTurnByUnit(generationSourceUnit, t, 4);
    goto c1;
b1:
    presentationTask->cb(1);
c1:
    if (UnitActor_IsQueueEmptyByUnit((u8 *)&Battle_GetContext()->actorManager, generationSourceUnit) == 0) goto b1;
    UnitActor_CopyDirectionAndPlacementToBattleSlot(generationSourceUnit);
    t = Dir_FromDelta((s8)(generationSourceTileX - replacementTargetTileX), (s8)(generationSourceTileY - replacementTargetTileY));
    generatedReplacementAtTile = Unit_CreateGeneratedReplacementAtTile(generationSourceUnit, replacementTargetTileX, replacementTargetTileY, t);
    UnitActor_GetOrCreateDefault((u8 *)&Battle_GetContext()->actorManager, generatedReplacementAtTile);
    UnitActor_SetVisibleByUnit(generatedReplacementAtTile, 0);
    goto c2;
b2:
    presentationTask->cb(1);
c2:
    if (Battle_GetContext()->spriteResourceCache.pendingLoads != 0) goto b2;
    if (UnitActor_IsQueueEmptyByUnit((u8 *)&Battle_GetContext()->actorManager, generatedReplacementAtTile) == 0) goto b2;
    goto c3;
b3:
    presentationTask->cb(1);
c3:
    if (MenuGraphics_GetUnitStripState() != 1) goto b3;
    goto c4;
b4:
    presentationTask->cb(1);
c4:
    if (MenuGraphics_AppendUnitResourceLoad(generatedReplacementAtTile) == 0) goto b4;
    BattleVisual_BeginPresentationContext(battleContext, 0, presentationTask);
    generationSourceUnit = BattleVisual_RequestUnitReplacementHideResource();
    Efx_WaitForHandleReadyOrAbsent(generationSourceUnit, presentationTask);
    EfxPool_CreateInstanceFromHandleThunk(generationSourceUnit);
    EfxPool_StartSequenceWithUnitPropertyByte(generationSourceUnit, generatedReplacementAtTile);
    presentationTask->cb(8);
    UnitActor_SetVisibleByUnit(generatedReplacementAtTile, 1);
    UnitActor_SetVisibleByUnit(replacementTargetUnit, 0);
    do {
        presentationTask->cb(1);
    } while (BattleVisual_IsUnitReplacementSequenceActive(generationSourceUnit) != 0);
    BattleVisual_RequestUnitReplacementEfxRelease(generationSourceUnit);
    t = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, replacementTargetUnit);
    UnitActor_Release((u8 *)&battleContext->actorManager, t);
    Unit_RemoveFromBattle(replacementTargetUnit);
    BattleVisual_EndPresentationContext(battleContext, presentationTask, 0, 0, 0);
    return generatedReplacementAtTile;
}

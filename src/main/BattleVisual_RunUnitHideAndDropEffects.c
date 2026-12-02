#include "battle_context.h"
#include "unit_actor.h"
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#include "battle_action.h"
extern void DropItemRenderer_Init(void *);
extern s32 Efx_RequestUnitHideSequenceResource(void);
extern void Efx_WaitForHandleReadyOrAbsent(s32, void *);
extern void EfxPool_CreateInstanceFromHandle(s32);
extern BattleUnitResult *Battle_GetPrimaryActionUnitList(BattleActionResult *);
extern BattleUnitResult *Battle_GetNextActionUnitEntry(BattleActionResult *, BattleUnitResult *);
extern s32 Unit_GetProperty(u32, s32);
extern BattleContext *Battle_GetContext(void);
extern u32 UnitActor_FindByUnit(u8 *actorManager, u32 unit);
extern BOOL UnitActor_IsVisible(UnitActor *actor);
extern void UnitActor_GetRenderPositionByUnit(u32, void *);
extern void Battle_StartFourPointCameraMove(s32, s32, s32);
extern s32 Battle_GetCameraMoveState(void);
extern void BattleVisual_RunUnitHideOrEffectSequence(u32, s32, s32, void *);
extern s32 UnitActor_IsVisibleByUnit(u32);
extern s32 UnitActor_GetAlphaByUnit(u32);
extern void UnitActor_QueueFadeByUnit(u32, s32, s32);
extern s32 UnitActor_IsQueueEmptyByUnit(s32, u32);
extern s32 DropItemRenderer_IsLoadFinished(void *);
extern void Unit_GetTilePosition(u32, void *, void *);
extern s32 DropItemRenderer_SpawnBounceAtTile(void *, s32, s32);
extern void Efx_RequestHandleReleaseThunk(s32);
extern s32 DropItemRenderer_HasInstances(void *);
extern void DropItemRenderer_Destroy(void *);
static inline BOOL hasf(u32 unit) { return (Unit_GetProperty(unit, 8) & 0x400) != 0; }
void BattleVisual_RunUnitHideAndDropEffects(BattleContext *battleContext, BattleActionResult *actionResultNode, void *unused, s32 flag)
{
    struct { u8 tileY; u8 tileX; s16 x; s16 y; s16 pad; u8 dropRendererStorage[0xf0]; } hideDropWorkspace;
    s32 unitHideHandle;
    BattleUnitResult *unitEntry;
    s32 actorNotVisible;
    u32 hidePlaybackFlags;
    DropItemRenderer_Init(hideDropWorkspace.dropRendererStorage);
    unitHideHandle = Efx_RequestUnitHideSequenceResource();
    Efx_WaitForHandleReadyOrAbsent(unitHideHandle, battleContext->task);
    EfxPool_CreateInstanceFromHandle(unitHideHandle);
    unitEntry = Battle_GetPrimaryActionUnitList(actionResultNode);
    goto next;
top:
    actorNotVisible = 0;
    Unit_GetProperty(unitEntry->unit, 2);
    {
        UnitActor *actor = (UnitActor *)UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unitEntry->unit);
        if (actor != 0) {
            if (UnitActor_IsVisible(actor) == 0) actorNotVisible = 1;
        }
    }
    if (flag == 0) {
        if (unitEntry->sameUnitSelfEffectRequested == 0 && hasf(unitEntry->unit)) goto adv;
    } else {
        if (unitEntry->sameUnitSelfEffectRequested != 0) goto adv;
        if (!hasf(unitEntry->unit)) goto adv;
    }
    if ((unitEntry->stateAnimationId & 0x7f) != 2 && actorNotVisible == 0) {
        UnitActor_GetRenderPositionByUnit(unitEntry->unit, &hideDropWorkspace.x);
        Battle_StartFourPointCameraMove(hideDropWorkspace.x - 0x80, hideDropWorkspace.y - 0x78, 0x10);
        goto c1;
b1:
        battleContext->task->yield(1);
c1:
        if (Battle_GetCameraMoveState() != 0) goto b1;
    }
    hidePlaybackFlags = unitEntry->stateAnimationId;
    switch (hidePlaybackFlags & 0x7f) {
    case 0:
        BattleVisual_RunUnitHideOrEffectSequence(unitEntry->unit, unitHideHandle, hidePlaybackFlags | (actorNotVisible != 0 ? 0x80 : 0), battleContext->task);
        break;
    case 1:
        BattleVisual_RunUnitHideOrEffectSequence(unitEntry->unit, unitHideHandle, hidePlaybackFlags | (actorNotVisible != 0 ? 0x80 : 0), battleContext->task);
        break;
    case 2: {
        UnitActor *actor = (UnitActor *)UnitActor_FindByUnit((u8 *)&battleContext->actorManager, unitEntry->unit);
        if (actor != 0) {
            actor->unk_f4 |= 1;
            if (UnitActor_IsVisibleByUnit(unitEntry->unit) != 0 && UnitActor_GetAlphaByUnit(unitEntry->unit) != 0) {
                UnitActor_QueueFadeByUnit(unitEntry->unit, 0x10, 1);
                goto c2;
b2:
                battleContext->task->yield(1);
c2:
                if (UnitActor_IsQueueEmptyByUnit((s32)&Battle_GetContext()->actorManager, unitEntry->unit) == 0) goto b2;
            }
        }
        break;
    }
    }
    if (unitEntry->dropItemId == 0) goto adv;
    goto c3;
b3:
    battleContext->task->yield(1);
c3:
    if (DropItemRenderer_IsLoadFinished(hideDropWorkspace.dropRendererStorage) == 0) goto b3;
    Unit_GetTilePosition(unitEntry->unit, &hideDropWorkspace.tileX, &hideDropWorkspace.tileY);
    goto c4;
b4:
    battleContext->task->yield(1);
c4:
    if (DropItemRenderer_SpawnBounceAtTile(hideDropWorkspace.dropRendererStorage, hideDropWorkspace.tileX, hideDropWorkspace.tileY) == 0) goto b4;
adv:
    unitEntry = Battle_GetNextActionUnitEntry(actionResultNode, unitEntry);
next:
    if (unitEntry != 0) goto top;
    Efx_RequestHandleReleaseThunk(unitHideHandle);
    goto c5;
b5:
    battleContext->task->yield(1);
c5:
    if (DropItemRenderer_IsLoadFinished(hideDropWorkspace.dropRendererStorage) == 0) goto b5;
    goto c6;
b6:
    battleContext->task->yield(1);
c6:
    if (DropItemRenderer_HasInstances(hideDropWorkspace.dropRendererStorage) != 0) goto b6;
    DropItemRenderer_Destroy(hideDropWorkspace.dropRendererStorage);
    return;
}

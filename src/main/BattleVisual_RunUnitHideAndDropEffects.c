#include "types.h"
#pragma opt_common_subs off
#pragma opt_loop_invariants off
typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } BattleUnitHideYieldPrefixView;
typedef struct { u8 pad0[0x9db8]; u8 actorManagerPrefix[8]; u8 pad[0xc000 + 0x90c - 0x9dc0]; BattleUnitHideYieldPrefixView *taskContext; } BattleUnitHideContextPrefixView;
typedef struct { u8 pad[0x10]; void *unit; u32 pad3; u16 hidePlaybackFlags; u8 pad2; u8 lo : 7; u8 hi : 1; u16 dropItemId; } BattleUnitHideActionEntryPrefixView;
typedef struct { u8 pad[0xf4]; u8 f4; } BattleUnitHideActorPrefixView;
extern void DropItemRenderer_Init(void *);
extern s32 Efx_RequestUnitHideSequenceResource(void);
extern void Efx_WaitForHandleReadyOrAbsent(s32, void *);
extern void EfxPool_CreateInstanceFromHandle(s32);
extern BattleUnitHideActionEntryPrefixView *Battle_GetPrimaryActionUnitList(void *);
extern BattleUnitHideActionEntryPrefixView *Battle_GetNextActionUnitEntry(void *, BattleUnitHideActionEntryPrefixView *);
extern s32 Unit_GetProperty(void *, s32);
extern s32 Battle_GetContext(void);
extern BattleUnitHideActorPrefixView *UnitActor_FindByUnit(s32, void *);
extern s32 UnitActor_IsVisible(void);
extern void UnitActor_GetRenderPositionByUnit(void *, void *);
extern void Battle_StartFourPointCameraMove(s32, s32, s32);
extern s32 Battle_GetCameraMoveState(void);
extern void BattleVisual_RunUnitHideOrEffectSequence(void *, s32, s32, void *);
extern s32 UnitActor_IsVisibleByUnit(void *);
extern s32 UnitActor_GetAlphaByUnit(void *);
extern void UnitActor_QueueFadeByUnit(void *, s32, s32);
extern s32 UnitActor_IsQueueEmptyByUnit(s32, void *);
extern s32 DropItemRenderer_IsLoadFinished(void *);
extern void Unit_GetTilePosition(void *, void *, void *);
extern s32 DropItemRenderer_SpawnBounceAtTile(void *, s32, s32);
extern void Efx_RequestHandleReleaseThunk(s32);
extern s32 DropItemRenderer_HasInstances(void *);
extern void DropItemRenderer_Destroy(void *);
static inline BOOL hasf(void *unit) { return (Unit_GetProperty(unit, 8) & 0x400) != 0; }
void BattleVisual_RunUnitHideAndDropEffects(BattleUnitHideContextPrefixView *battleContext, void *actionResultNode, void *unused, s32 flag)
{
    struct { u8 tileY; u8 tileX; s16 x; s16 y; s16 pad; u8 dropRendererStorage[0xf0]; } hideDropWorkspace;
    s32 unitHideHandle;
    BattleUnitHideActionEntryPrefixView *unitEntry;
    s32 actorNotVisible;
    u32 hidePlaybackFlags;
    DropItemRenderer_Init(hideDropWorkspace.dropRendererStorage);
    unitHideHandle = Efx_RequestUnitHideSequenceResource();
    Efx_WaitForHandleReadyOrAbsent(unitHideHandle, battleContext->taskContext);
    EfxPool_CreateInstanceFromHandle(unitHideHandle);
    unitEntry = Battle_GetPrimaryActionUnitList(actionResultNode);
    goto next;
top:
    actorNotVisible = 0;
    Unit_GetProperty(unitEntry->unit, 2);
    {
        BattleUnitHideActorPrefixView *actor = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, unitEntry->unit);
        if (actor != 0) {
            if (UnitActor_IsVisible() == 0) actorNotVisible = 1;
        }
    }
    if (flag == 0) {
        if (unitEntry->hi == 0 && hasf(unitEntry->unit)) goto adv;
    } else {
        if (unitEntry->hi != 0) goto adv;
        if (!hasf(unitEntry->unit)) goto adv;
    }
    if ((unitEntry->hidePlaybackFlags & 0x7f) != 2 && actorNotVisible == 0) {
        UnitActor_GetRenderPositionByUnit(unitEntry->unit, &hideDropWorkspace.x);
        Battle_StartFourPointCameraMove(hideDropWorkspace.x - 0x80, hideDropWorkspace.y - 0x78, 0x10);
        goto c1;
b1:
        battleContext->taskContext->yieldCallback(1);
c1:
        if (Battle_GetCameraMoveState() != 0) goto b1;
    }
    hidePlaybackFlags = unitEntry->hidePlaybackFlags;
    switch (hidePlaybackFlags & 0x7f) {
    case 0:
        BattleVisual_RunUnitHideOrEffectSequence(unitEntry->unit, unitHideHandle, hidePlaybackFlags | (actorNotVisible != 0 ? 0x80 : 0), battleContext->taskContext);
        break;
    case 1:
        BattleVisual_RunUnitHideOrEffectSequence(unitEntry->unit, unitHideHandle, hidePlaybackFlags | (actorNotVisible != 0 ? 0x80 : 0), battleContext->taskContext);
        break;
    case 2: {
        BattleUnitHideActorPrefixView *actor = UnitActor_FindByUnit((s32)battleContext->actorManagerPrefix, unitEntry->unit);
        if (actor != 0) {
            actor->f4 |= 1;
            if (UnitActor_IsVisibleByUnit(unitEntry->unit) != 0 && UnitActor_GetAlphaByUnit(unitEntry->unit) != 0) {
                UnitActor_QueueFadeByUnit(unitEntry->unit, 0x10, 1);
                goto c2;
b2:
                battleContext->taskContext->yieldCallback(1);
c2:
                if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x9db8, unitEntry->unit) == 0) goto b2;
            }
        }
        break;
    }
    }
    if (unitEntry->dropItemId == 0) goto adv;
    goto c3;
b3:
    battleContext->taskContext->yieldCallback(1);
c3:
    if (DropItemRenderer_IsLoadFinished(hideDropWorkspace.dropRendererStorage) == 0) goto b3;
    Unit_GetTilePosition(unitEntry->unit, &hideDropWorkspace.tileX, &hideDropWorkspace.tileY);
    goto c4;
b4:
    battleContext->taskContext->yieldCallback(1);
c4:
    if (DropItemRenderer_SpawnBounceAtTile(hideDropWorkspace.dropRendererStorage, hideDropWorkspace.tileX, hideDropWorkspace.tileY) == 0) goto b4;
adv:
    unitEntry = Battle_GetNextActionUnitEntry(actionResultNode, unitEntry);
next:
    if (unitEntry != 0) goto top;
    Efx_RequestHandleReleaseThunk(unitHideHandle);
    goto c5;
b5:
    battleContext->taskContext->yieldCallback(1);
c5:
    if (DropItemRenderer_IsLoadFinished(hideDropWorkspace.dropRendererStorage) == 0) goto b5;
    goto c6;
b6:
    battleContext->taskContext->yieldCallback(1);
c6:
    if (DropItemRenderer_HasInstances(hideDropWorkspace.dropRendererStorage) != 0) goto b6;
    DropItemRenderer_Destroy(hideDropWorkspace.dropRendererStorage);
    return;
}

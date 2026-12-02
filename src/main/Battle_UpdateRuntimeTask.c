#include "battle_context.h"
#include "map_projection.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern s32 Battle_GetCameraMoveState(void);
extern s32 CameraCurve_Update(void *curve);
extern void Battle_ApplyPendingUnitWindowSelections(void);
extern s32 MapCursor_GetMode(void);
extern void MapCursor_GetTilePosition(s16 *tileXOut, s16 *tileHeightOut, s16 *tileYOut);
extern s32 UiWindow_GetFixedPointValueState(void);
extern void UiWindow_ShowFixedPointValue(s32 v);
extern void UiWindow_SetFixedPointValue(s32 fixedPointValue);
extern void UnitActorManager_StepPendingMovements(void *actorManager);
extern void MapCursor_UpdatePositionSnapshot(void);
extern void BattleVisual_UpdateDirectionCursorBlink(u32 v);
extern void SpriteResource_PurgeUnusedGraphics(void *cache);
extern void SpriteResource_UpdateLoads(void *cache);
extern void UnitActorManager_ProcessCommandQueues(void *actorManager);
extern s32 Battle_UpdateUnitSelectionFromInput(void *actorManager, s32 currentSelectionUnit, s32 fallbackSelectionUnit, u32 unused, s32 d);
extern void UnitActorManager_UpdateActorVisualStates(void *actorManager);
extern void BattleVisual_UpdateActiveDisplaysAndIndicatorQueues(u32 displayContext);
extern void SpriteAnim_UpdateAll(void *manager);
extern const u8 gBattleRuntimeCurrentUnitQueryArgumentFormat[], gBattleRuntimeFallbackUnitQueryArgumentFormat[], gBattleRuntimeUnitSelectionChangeArgumentFormat[];


void Battle_UpdateRuntimeTask(void)
{
    s16 x8, cursorHeight, x4;
    s32 fixedPointValueState, currentSelectionUnit, fallbackSelectionUnit, selectedUnit, r7;
    if (Battle_GetContext() == 0) return;
    if (Battle_GetCameraMoveState() != 0) {
        if (CameraCurve_Update(Battle_GetContext()->cameraCurve) != 0) Battle_GetContext()->cameraMoveState = 0;
    }
    Battle_ApplyPendingUnitWindowSelections();
    if (Battle_GetContext()->battleFlags & 2) {
        if (MapCursor_GetMode() != 0) {
            MapCursor_GetTilePosition(&x8, &cursorHeight, &x4);
            Map_GetTileSurfaceWorldPosition(&x8, &cursorHeight, &x4, x8 & 0xff, x4 & 0xff);
            Battle_GetContext()->cursorHeight = cursorHeight;
        }
        fixedPointValueState = UiWindow_GetFixedPointValueState();
        if (fixedPointValueState == 0 || fixedPointValueState == 6) {
            UiWindow_ShowFixedPointValue(Battle_GetContext()->cursorHeight);
        } else {
            BattleContext *battleContext = Battle_GetContext();
            if (battleContext->shownCursorHeight != Battle_GetContext()->cursorHeight) UiWindow_SetFixedPointValue(Battle_GetContext()->cursorHeight);
        }
        {
            BattleContext *battleContext = Battle_GetContext();
            battleContext->shownCursorHeight = Battle_GetContext()->cursorHeight;
        }
    }
    if (Battle_GetContext()->actorManager.unk_26ac == 1) UnitActorManager_StepPendingMovements(&Battle_GetContext()->actorManager);
    MapCursor_UpdatePositionSnapshot();
    if ((u32)Battle_GetContext()->directionCursor != 0) BattleVisual_UpdateDirectionCursorBlink((u32)Battle_GetContext()->directionCursor);
    SpriteResource_PurgeUnusedGraphics((void *)Battle_GetContext());
    SpriteResource_UpdateLoads((void *)Battle_GetContext());
    UnitActorManager_ProcessCommandQueues(&Battle_GetContext()->actorManager);
    if (Battle_GetContext()->battleFlags & 1) {
        ScriptVm_PushArguments(Battle_GetContext()->battleScriptVm, gBattleRuntimeCurrentUnitQueryArgumentFormat);
        currentSelectionUnit = ScriptVm_CallFunction(Battle_GetContext()->battleScriptVm, 4, 1);
        ScriptVm_PushArguments(Battle_GetContext()->battleScriptVm, gBattleRuntimeFallbackUnitQueryArgumentFormat);
        fallbackSelectionUnit = ScriptVm_CallFunction(Battle_GetContext()->battleScriptVm, 6, 1);
        r7 = (Battle_GetContext()->battleFlags & 0x10) ? 1 : 0;
        {
            BattleContext *battleContext = Battle_GetContext();
            selectedUnit = Battle_UpdateUnitSelectionFromInput(&battleContext->actorManager, currentSelectionUnit, fallbackSelectionUnit, Battle_GetContext()->readinessSubtractedUnit, r7);
        }
        {
            BattleContext *battleContext = Battle_GetContext();
            battleContext->battleFlags &= ~0x10;
        }
        if (selectedUnit != currentSelectionUnit) {
            ScriptVm_PushArguments(Battle_GetContext()->battleScriptVm, gBattleRuntimeUnitSelectionChangeArgumentFormat, selectedUnit);
            ScriptVm_CallFunction(Battle_GetContext()->battleScriptVm, 5, 1);
        }
    }
    UnitActorManager_UpdateActorVisualStates(&Battle_GetContext()->actorManager);
    if ((u32)Battle_GetContext()->displayRuntime != 0) BattleVisual_UpdateActiveDisplaysAndIndicatorQueues((u32)Battle_GetContext()->displayRuntime);
    SpriteAnim_UpdateAll(&Battle_GetContext()->spriteAnimManager);
    UnitActorManager_StepFrameSequences(&Battle_GetContext()->actorManager.frameSequenceState);
}

#include "battle_context.h"
#include "unit_actor.h"
#include "script_vm.h"
extern const char gScriptBuiltinFadeOutAndRemoveUnitArgumentFormat[];
extern BattleContext *Battle_GetContext(void);
extern UnitActor *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern void UnitActor_SetAlpha(void *actor, s32 alpha);
extern s32 UiWindow_GetSharedMessageWindowUnit(s32 windowId);
extern s32 UiWindow_GetSharedMessageWindowState(s32 windowId);
extern void Battle_SetUnitWindowSelection(s32 unit, s32 requestUnitSelection, s32 windowIndex, s32 selectionDescriptor);
extern void UnitActor_Release(u8 *actorManager, void *actor);
extern void Unit_RemoveFromBattle(s32 unit);
s32 ScriptBuiltin_FadeOutAndRemoveUnit(void *vm, u32 functionId)
{
    s32 unit, alphaStep;
    UnitActor *unitActor;
    s32 v, windowIndex, t, z;
    s32 windowUnit;
    ScriptVm_ReadArguments(vm, gScriptBuiltinFadeOutAndRemoveUnitArgumentFormat, &unit, &alphaStep);
    unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    v = unitActor->alpha;
    if (unitActor != 0) {
        t = 1;
    w:
        v -= alphaStep;
        if (v > 0) {
            UnitActor_SetAlpha(unitActor, (u8)v);
            Battle_GetContext()->task->yield(t);
            goto w;
        }
        windowIndex = 0;
        t = 1;
        z = 0;
        v = 1;
        goto cond;
    body:
        windowUnit = UiWindow_GetSharedMessageWindowUnit(windowIndex);
        if (windowUnit != 0 && windowUnit == unit) {
            if (UiWindow_GetSharedMessageWindowState(windowIndex) != 6 && UiWindow_GetSharedMessageWindowState(windowIndex) != 0) {
                Battle_SetUnitWindowSelection(z, z, windowIndex, z);
                Battle_GetContext()->task->yield(v);
            }
        w2:
            if (UiWindow_GetSharedMessageWindowState(windowIndex) != 6 && UiWindow_GetSharedMessageWindowState(windowIndex) != 0) {
                Battle_GetContext()->task->yield(t);
                goto w2;
            }
        }
        windowIndex++;
    cond:
        if (windowIndex < 2) goto body;
        UnitActor_Release((u8 *)&Battle_GetContext()->actorManager, unitActor);
        Unit_RemoveFromBattle(unit);
    }
    return 2;
}

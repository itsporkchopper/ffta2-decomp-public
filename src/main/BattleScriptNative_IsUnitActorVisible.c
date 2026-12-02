#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptNativeIsUnitActorVisibleArgumentFormat[];
extern u32 UnitActor_IsVisible(void *);
s32 BattleScriptNative_IsUnitActorVisible(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 unit;
    void *actor;
    u32 visible;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeIsUnitActorVisibleArgumentFormat, &unit);
    actor = UnitActor_FindByUnit(&Battle_GetContext()->actorManager, unit);
    if (actor == 0) visible = 0; else visible = UnitActor_IsVisible(actor);
    vmView->intResult = visible;
    return 2;
}

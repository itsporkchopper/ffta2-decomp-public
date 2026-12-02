#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptSetUnitActorDirectionArgumentFormat[];
extern s32 UnitActor_GetAnimationId(void *);
extern s32 UnitActor_SwitchAnimation(void *, void *, s32, s32, s32, s32, s32);
typedef struct { void (*f[4])(s32); } ScriptTaskCallbacksAccess;
typedef struct { ScriptTaskCallbacksAccess *task; } BattleScriptContextAccess;
s32 BattleScriptNative_SetUnitActorDirection(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 unitKey, directionCode;
    BattleScriptContextAccess *context;
    void *actor;
    BattleContext *battleContext;
    s32 animationId;
    context = vmView->clientContext;
    ScriptVm_ReadArguments(vmView, gBattleScriptSetUnitActorDirectionArgumentFormat, &unitKey, &directionCode);
    actor = UnitActor_FindByUnit(&Battle_GetContext()->actorManager, unitKey);
    for (;;) {
        battleContext = Battle_GetContext();
        animationId = UnitActor_GetAnimationId(actor);
        if (UnitActor_SwitchAnimation(&battleContext->actorManager, actor, animationId, (u8)directionCode, 0, 0, 0) != 0) break;
        context->task->f[3](1);
    }
    return 2;
}

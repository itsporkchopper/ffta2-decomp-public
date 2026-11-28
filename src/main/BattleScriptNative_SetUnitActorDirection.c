#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptSetUnitActorDirectionArgumentFormat[];
extern s32 UnitActor_GetAnimationId(void *);
extern s32 UnitActor_SwitchAnimation(void *, void *, s32, s32, s32, s32, s32);
typedef struct { void (*f[4])(s32); } ScriptTaskCallbacksAccess;
typedef struct { ScriptTaskCallbacksAccess *v; } BattleScriptContextAccess;
typedef struct { u8 pad[0x2d0]; BattleScriptContextAccess *context; } BattleScriptVmAccess;
s32 BattleScriptNative_SetUnitActorDirection(void *vmContext, u32 functionId)
{
    BattleScriptVmAccess *vmView = vmContext;
    s32 unitKey, directionCode;
    BattleScriptContextAccess *context;
    void *actor;
    u8 *battleContext;
    s32 animationId;
    context = vmView->context;
    ScriptVm_ReadArguments(vmView, gBattleScriptSetUnitActorDirectionArgumentFormat, &unitKey, &directionCode);
    actor = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unitKey);
    for (;;) {
        battleContext = Battle_GetContext();
        animationId = UnitActor_GetAnimationId(actor);
        if (UnitActor_SwitchAnimation(battleContext + 0x1b8 + 0x9c00, actor, animationId, (u8)directionCode, 0, 0, 0) != 0) break;
        context->v->f[3](1);
    }
    return 2;
}

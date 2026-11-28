#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern const char gBattleScriptPlayUnitActorAnimationArgumentFormat[];
extern void UnitActor_QueueAnimationByUnit(s32, u16, u8, s32, s32);
extern s32 UnitActor_IsQueueEmptyByUnit(void *, s32);
typedef struct { u8 pad[0xc]; void (*f)(s32); } ScriptTaskCallbacksAccess;
typedef struct { u8 pad[0x2d0]; struct { ScriptTaskCallbacksAccess *v; } *context; } BattleScriptVmAccess;
s32 BattleScriptNative_PlayUnitActorAnimation(void *vmContext, u32 functionId)
{
    BattleScriptVmAccess *vmView = vmContext;
    s32 unitKey, animationId, directionCode;
    void *context = vmView->context;
    ScriptVm_ReadArguments(vmView, gBattleScriptPlayUnitActorAnimationArgumentFormat, &unitKey, &animationId, &directionCode);
    UnitActor_QueueAnimationByUnit(unitKey, animationId, directionCode, 0, 0);
    do {
        ((struct { ScriptTaskCallbacksAccess *v; } *)context)->v->f(1);
    } while (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unitKey) == 0);
    return 2;
}

#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptRequestEffectReleaseArgumentFormat[];
extern void Efx_RequestHandleRelease(s32);
s32 BattleScriptNative_RequestEffectRelease(void *vm, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vm, gBattleScriptRequestEffectReleaseArgumentFormat, &a);
    Efx_RequestHandleRelease(a);
    return 2;
}

#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeStartPooledEfxSequenceArgumentFormat[];
extern void EfxPool_StartSequenceThunk(s32, s32);
s32 BattleScriptNative_StartPooledEffectSequence(void *s, u32 functionId)
{
    s32 a, b;
    s32 k;
    ScriptVm_ReadArguments(s, gBattleScriptNativeStartPooledEfxSequenceArgumentFormat, &a, &b);
    switch (b) {
    case 1: k = 1; break;
    case 2: k = 2; break;
    default: k = 3; break;
    }
    EfxPool_StartSequenceThunk(a, k);
    return 2;
}

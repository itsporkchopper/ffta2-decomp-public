#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptStartCurrentEffectSequenceArgumentFormat[];
extern void Efx_StartHandleSequence(void *, s32);
typedef struct { u8 pad[0x110]; void *f110; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 BattleScriptNative_StartCurrentEffectSequence(S *s)
{
    s32 a;
    W *w = s->f2d0;
    ScriptVm_ReadArguments(s, gBattleScriptStartCurrentEffectSequenceArgumentFormat, &a);
    Efx_StartHandleSequence(w->f110, a);
    return 2;
}

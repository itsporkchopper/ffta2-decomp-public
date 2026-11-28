#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeStartSoundSequenceArgumentFormat[];
extern void SndPlayer_Start(s32, s32);
s32 BattleScriptNative_StartSoundSequence(void *vm, u32 functionId)
{
    s32 a, b;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeStartSoundSequenceArgumentFormat, &a, &b);
    SndPlayer_Start(a, b);
    return 2;
}

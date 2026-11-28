#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeUnloadSoundArchiveArgumentFormat[];
extern void SndPlayer_UnloadArchive(s32);
s32 BattleScriptNative_UnloadSoundArchive(void *vm, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeUnloadSoundArchiveArgumentFormat, &a);
    SndPlayer_UnloadArchive(a);
    return 2;
}

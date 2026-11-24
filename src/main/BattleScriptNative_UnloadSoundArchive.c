#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de3c[];
extern void SndPlayer_UnloadArchive(s32);
s32 BattleScriptNative_UnloadSoundArchive(void *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211de3c, &a);
    SndPlayer_UnloadArchive(a);
    return 2;
}

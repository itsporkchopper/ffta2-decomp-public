#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de2c[];
extern void SndPlayer_Start(s32, s32);
s32 BattleScriptNative_StartSoundSequence(void *s)
{
    s32 a, b;
    ScriptVm_ReadArguments(s, data_0211de2c, &a, &b);
    SndPlayer_Start(a, b);
    return 2;
}

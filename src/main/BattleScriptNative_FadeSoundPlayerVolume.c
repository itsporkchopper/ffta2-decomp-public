#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de34[];
extern void SndPlayer_FadeVolume(s32, s32, s32);
s32 BattleScriptNative_FadeSoundPlayerVolume(void *s)
{
    s32 a, b, c;
    ScriptVm_ReadArguments(s, data_0211de34, &a, &b, &c);
    SndPlayer_FadeVolume(a, b, c);
    return 2;
}

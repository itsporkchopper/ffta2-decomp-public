#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeFadeSoundPlayerVolumeArgumentFormat[];
extern void SndPlayer_FadeVolume(s32, s32, s32);
s32 BattleScriptNative_FadeSoundPlayerVolume(void *vm, u32 functionId)
{
    s32 a, b, c;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeFadeSoundPlayerVolumeArgumentFormat, &a, &b, &c);
    SndPlayer_FadeVolume(a, b, c);
    return 2;
}

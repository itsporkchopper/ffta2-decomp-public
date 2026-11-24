#include "types.h"

typedef struct {
    u8 pad0[0x12];
    char name[0x18];
    u8 f2a;
    u32 f2c;
    u8 lo : 1;
    u8 vol : 7;
} S;
extern const char data_0211bfbc[], data_0211bfd0[], data_0211bfe4[], data_0211bfec[];
extern s32 SndPlayer_FinishArchiveLoad(void);
extern void SndPlayer_FadeVolume(u32, s32, s32);
extern void SndPlayer_Start(u32, s32);
extern s32 strstr(char *, const char *);
extern void Sound_SetBattleEffectVolumePercent(s32);
extern void Sound_PlayBattleEffect(s32);
extern void Sound_SetMenuEffectVolumePercent(s32);
extern void Sound_PlayMenuEffect(s32);
extern u32 EventAudio_GetPlayer(s32);
extern u32 func_020f9bdc(void);

void EfxAudio_PlaySoundEvent(void *a, S *s)
{
    if (s->f2c != 0 && SndPlayer_FinishArchiveLoad() != 0) {
        SndPlayer_FadeVolume(s->f2c, 0, 100 - s->vol);
        SndPlayer_Start(s->f2c, s->f2a - 1);
        return;
    }
    if (strstr(s->name, data_0211bfbc) != 0) {
        Sound_SetBattleEffectVolumePercent(100 - s->vol);
        Sound_PlayBattleEffect(s->f2a - 1);
        return;
    }
    if (strstr(s->name, data_0211bfd0) != 0) {
        Sound_SetMenuEffectVolumePercent(100 - s->vol);
        Sound_PlayMenuEffect(s->f2a - 1);
        return;
    }
    if (strstr(s->name, data_0211bfe4) != 0) {
        u32 r = EventAudio_GetPlayer(1);
        if (r == 0) return;
        SndPlayer_Start(r, s->f2a - 1);
        return;
    }
    if (strstr(s->name, data_0211bfec) == 0) return;
    if (func_020f9bdc() == 0) return;
    Sound_SetBattleEffectVolumePercent(100 - s->vol);
    SndPlayer_Start(func_020f9bdc(), s->f2a - 1);
}

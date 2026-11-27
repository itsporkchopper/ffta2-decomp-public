#include "types.h"

typedef struct G { s32 f0; s32 f4; s32 f8; } G;
extern G gEfxSequenceAndPresentationControlStorage;
extern void MenuGraphics_ResumeUnitStripUpdates(void);
extern void AudioStream_FadeVolumePercent(u32 a);
extern void Sound_SetBattleEffectVolumePercent(u32 a);
extern void Sound_SetMenuEffectVolumePercent(u32 a);
extern void EfxAux_SetSharedPlaybackBuffersSuspended(u32 a);
extern void EfxMapController_InterruptOrRestoreSequence(u32 a, u32 b);
extern void Map_ResumeAllTextureAnimations(void);
extern void Map_SetRectangleCutoutsEnabled(u32 a);

void Efx_EndBattlePresentationOverrides(void)
{
    MenuGraphics_ResumeUnitStripUpdates();
    if (gEfxSequenceAndPresentationControlStorage.f4 != -1) {
        AudioStream_FadeVolumePercent(0x3c);
    }
    Sound_SetBattleEffectVolumePercent(0x64);
    Sound_SetMenuEffectVolumePercent(0x64);
    EfxAux_SetSharedPlaybackBuffersSuspended(0);
    EfxMapController_InterruptOrRestoreSequence(0, 1);
    Map_ResumeAllTextureAnimations();
    if (gEfxSequenceAndPresentationControlStorage.f8 == 0) return;
    gEfxSequenceAndPresentationControlStorage.f8 = 0;
    Map_SetRectangleCutoutsEnabled(1);
}

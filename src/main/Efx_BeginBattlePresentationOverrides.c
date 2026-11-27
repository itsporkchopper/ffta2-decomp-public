#include "types.h"

typedef struct G { s32 f0; s32 f4; s32 f8; } G;
extern G gEfxSequenceAndPresentationControlStorage;
extern void MenuGraphics_SuspendUnitStripUpdates(void);
extern s32 AudioStream_GetVolumePercent(void);
extern void AudioStream_FadeVolumePercent(u32 a, s32 b);
extern void EfxAux_SetSharedPlaybackBuffersSuspended(u32 a);
extern void EfxMapController_InterruptOrRestoreSequence(u32 a, u32 b);
extern void Map_PauseAllTextureAnimations(void);
extern s32 Map_HasActiveRectangleCutouts(void);
extern void Task_Create(u32 a, void *f, u32 c, u32 d);
extern void Efx_DisableMapCutoutsAfterDelayTask(void);

void Efx_BeginBattlePresentationOverrides(u32 p)
{
    s32 r;
    MenuGraphics_SuspendUnitStripUpdates();
    if (p < 0x289 || p > 0x289 + 0xc) {
        r = AudioStream_GetVolumePercent();
        gEfxSequenceAndPresentationControlStorage.f4 = r;
        AudioStream_FadeVolumePercent(0x3c, r / 2);
    } else {
        gEfxSequenceAndPresentationControlStorage.f4 = 0x288 - 0x289;
    }
    EfxAux_SetSharedPlaybackBuffersSuspended(1);
    EfxMapController_InterruptOrRestoreSequence(1, 1);
    Map_PauseAllTextureAnimations();
    if (Map_HasActiveRectangleCutouts() != 0) {
        Task_Create(5, Efx_DisableMapCutoutsAfterDelayTask, 0x400, 0xad);
    } else {
        gEfxSequenceAndPresentationControlStorage.f8 = 0;
    }
}

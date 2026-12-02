#include "efx_sequence_state.h"

typedef struct {
    u8 pad0[0x1dc]; u16 releaseFadeDurationTicks, releaseFadeRemainingTicks; u32 releaseFadeAlphaMultiplierFx12; u8 pad1[8];
    u8 b0 : 2; u8 releaseOtherCommandsFadeActive : 1; u8 releaseMatchingCommandsFadeActive : 1; u8 pad2 : 4;
    u8 pad3[0xb];
    s32 releaseSerial;
} EfxOtherCommandReleaseInstanceView;
extern EfxOtherCommandReleaseInstanceView *gEfxCurrentInstance;

void EfxSequence_RequestReleaseOtherCommands(EfxSequenceContext *sequence, EfxCommandContext *retainedCommand,
    s32 fadeDurationTicks)
{
    if (sequence == 0 || retainedCommand == 0) return;
    if (fadeDurationTicks < 2) {
        EfxSequence_ReleaseCommandsExceptEntry(sequence, retainedCommand);
        return;
    }
    gEfxCurrentInstance->releaseOtherCommandsFadeActive = 1;
    gEfxCurrentInstance->releaseMatchingCommandsFadeActive = 0;
    gEfxCurrentInstance->releaseSerial = retainedCommand->serial;
    gEfxCurrentInstance->releaseFadeDurationTicks = fadeDurationTicks;
    gEfxCurrentInstance->releaseFadeRemainingTicks = fadeDurationTicks;
    gEfxCurrentInstance->releaseFadeAlphaMultiplierFx12 = 0x1000;
}

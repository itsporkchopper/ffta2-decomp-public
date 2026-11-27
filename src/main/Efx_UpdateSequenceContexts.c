#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off

typedef struct {
    u8 pad0[0x1dc];
    u16 releaseFadeDurationTicks;
    u16 releaseFadeRemainingTicks;
    s32 releaseFadeAlphaMultiplierFx12;
    u8 pad1[0x8];
    u8 f1ec_0 : 2;
    u8 releaseOtherCommandsFadeActive : 1;
    u8 releaseMatchingCommandsFadeActive : 1;
    u8 pad2[3];
    s32 f1f0;
    s32 f1f4;
    s32 releaseSerial;
} EfxSequenceReleaseInstanceAccessView;
typedef struct { void *sequences[16]; s32 wholeUpdateAccumulator; s32 updateAccumulatorFx12; } EfxSequenceSlotClockView;
extern EfxSequenceReleaseInstanceAccessView *gEfxCurrentInstance;
extern EfxSequenceSlotClockView *gEfxCurrentSequenceSlots;
extern struct { u32 nodeUpdateTickCounter; u32 activeNodeHeadAddress; } *gEfxCurrentNodeContext;
extern void EfxSequence_ReleaseCommandsExceptSerial(void *, s32);
extern void EfxSequence_ReleaseCommandBySerial(void *, s32);
extern s32 _s32_div_f(s32, s32);
extern void EfxNode_UpdateAll(s32);
extern s32 EfxSequence_Update(void *, s32);
extern void EfxSequence_ClearCommands(void *);
extern void Mem_FreeAny(void *);

#define GP (*(EfxSequenceReleaseInstanceAccessView **)g)
#define GG ((EfxSequenceReleaseInstanceAccessView *)g)

BOOL Efx_UpdateSequenceContexts(s32 deltaFx12)
{
    void *g;
    s32 sequenceSlotIndex;
    s32 updateDeltaFx12;
    s32 hasWork;
    updateDeltaFx12 = deltaFx12;
    g = &gEfxCurrentInstance;
    hasWork = 0;
    if (GP->releaseOtherCommandsFadeActive) {
        GP->releaseFadeRemainingTicks -= updateDeltaFx12 >> 12;
        if (GP->releaseFadeRemainingTicks == 0) {
            sequenceSlotIndex = hasWork;
            goto c1;
b1:
            if (gEfxCurrentSequenceSlots->sequences[sequenceSlotIndex]) EfxSequence_ReleaseCommandsExceptSerial(gEfxCurrentSequenceSlots->sequences[sequenceSlotIndex], (s16)GP->releaseSerial);
            sequenceSlotIndex++;
c1:
            if (sequenceSlotIndex < 16) goto b1;
            gEfxCurrentInstance->releaseOtherCommandsFadeActive = 0;
        } else {
            GP->releaseFadeAlphaMultiplierFx12 = GP->releaseFadeRemainingTicks << 12;
            g = GP;
            GG->releaseFadeAlphaMultiplierFx12 = _s32_div_f(GG->releaseFadeAlphaMultiplierFx12, GG->releaseFadeDurationTicks);
        }
    }
    g = &gEfxCurrentInstance;
    if (GP->releaseMatchingCommandsFadeActive) {
        GP->releaseFadeRemainingTicks -= updateDeltaFx12 >> 12;
        if (GP->releaseFadeRemainingTicks == 0) {
            sequenceSlotIndex = 0;
            goto c2;
b2:
            if (gEfxCurrentSequenceSlots->sequences[sequenceSlotIndex]) EfxSequence_ReleaseCommandBySerial(gEfxCurrentSequenceSlots->sequences[sequenceSlotIndex], (s16)GP->releaseSerial);
            sequenceSlotIndex++;
c2:
            if (sequenceSlotIndex < 16) goto b2;
            gEfxCurrentInstance->releaseMatchingCommandsFadeActive = 0;
        } else {
            GP->releaseFadeAlphaMultiplierFx12 = GP->releaseFadeRemainingTicks << 12;
            g = GP;
            GG->releaseFadeAlphaMultiplierFx12 = _s32_div_f(GG->releaseFadeAlphaMultiplierFx12, GG->releaseFadeDurationTicks);
        }
    }
    EfxNode_UpdateAll(updateDeltaFx12);
    sequenceSlotIndex = 0;
    gEfxCurrentSequenceSlots->updateAccumulatorFx12 = (s32)(((u32)gEfxCurrentSequenceSlots->updateAccumulatorFx12 + (u32)updateDeltaFx12) & 0x7fffffffu);
    goto c3;
b3:
    if (gEfxCurrentSequenceSlots->sequences[sequenceSlotIndex] != 0) {
        if (EfxSequence_Update(gEfxCurrentSequenceSlots->sequences[sequenceSlotIndex], updateDeltaFx12) == 0) {
            EfxSequence_ClearCommands(gEfxCurrentSequenceSlots->sequences[sequenceSlotIndex]);
            Mem_FreeAny(gEfxCurrentSequenceSlots->sequences[sequenceSlotIndex]);
            gEfxCurrentSequenceSlots->sequences[sequenceSlotIndex] = 0;
            hasWork = 1;
        } else {
            hasWork = 1;
        }
    }
    sequenceSlotIndex++;
c3:
    if (sequenceSlotIndex < 16) goto b3;
    gEfxCurrentSequenceSlots->wholeUpdateAccumulator = gEfxCurrentSequenceSlots->updateAccumulatorFx12 >> 12;
    if (gEfxCurrentNodeContext->activeNodeHeadAddress != 0) hasWork = 1;
    return hasWork != 0;
}

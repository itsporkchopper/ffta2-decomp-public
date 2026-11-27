#include "types.h"
typedef struct { u32 pad : 8; u32 temporaryPreviewSoundPlayerLoadEnabled : 1; } MenuGraphicsPreviewSoundSaveFlagsView;
typedef struct { u8 pad[0xc]; void (*yieldToScheduler)(s32); } MenuGraphicsTaskYieldContextPrefix;
typedef struct { s32 state; u8 pad[0x24]; } MenuGraphicsUnitPreviewStateView;
typedef struct { u32 pad : 13; u32 m : 3; u32 rest : 16; u8 p4[0x3c]; u16 w40; u16 p42; u16 w44; u16 p46; u16 w48 : 6; u16 q48 : 10; u16 w4a : 6; u16 q4a : 10; } Dc;
typedef struct { u16 v : 6; } W6;
typedef struct { u16 priority : 2; } MenuGraphicsBgPriorityRegisterView;
extern MenuGraphicsUnitPreviewStateView gMenuGraphicsFirstUnitPreviewState[];
extern struct { u8 pad[0x76f]; u8 previewScrollStepIndex; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern struct { u8 pad[0x10]; u32 mirroredPreviewSequenceComplete; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern MenuGraphicsPreviewSoundSaveFlagsView *SaveData_GetSecondaryBlockThunk(void);
extern void EventAudio_StartTemporarySoundEffectPlayerTask(void);
extern s32 EventAudio_IsTemporarySoundEffectPlayerLoaded(void);
extern u32 G2S_GetBG0CharPtr(void);
extern u32 G2S_GetBG3CharPtr(void);
extern u32 G2S_GetBG0ScrPtr(void);
extern u32 G2S_GetBG3ScrPtr(void);
extern void MI_CpuCopy8(u32, u32, s32);
extern void MI_CpuFill8(u32, s32, s32);
extern u32 Mem_AllocSigned(s32, s32);
extern void Mem_FreeThunk(u32);
extern void MenuGraphics_StepUnitPreviewDrop(void);
extern s32 MenuGraphics_PollMirroredUnitPreviewLoads(u32, u32);
extern s32 MenuGraphics_StepUnitPreviewOverlayDrop(void);
extern s32 MenuGraphics_StepUnitPreviewScroll(void);
extern u32 EventAudio_GetLoadedSoundEffectPlayer(void);
extern void SndPlayer_Start(u32, s32);
extern void EventAudio_UnloadTemporarySoundEffectArchive(void);
extern s32 EventAudio_IsTemporarySoundEffectPlayerTaskIdle(void);
#pragma opt_strength_reduction off
void MenuGraphics_RunMirroredUnitPreviewSequence(MenuGraphicsTaskYieldContextPrefix *taskContext) {
    u32 bg0CopySource;
    u32 previewCharacterScratch;
    u32 previewPaletteScratch;
    s32 previewIndex;
    s32 firstPreviewSoundPending;
    firstPreviewSoundPending = 1;
    if (SaveData_GetSecondaryBlockThunk()->temporaryPreviewSoundPlayerLoadEnabled) {
        EventAudio_StartTemporarySoundEffectPlayerTask();
        goto c1;
b1:
    taskContext->yieldToScheduler(1);
c1:
    if (EventAudio_IsTemporarySoundEffectPlayerLoaded() == 0) goto b1;
    }
    ((volatile MenuGraphicsBgPriorityRegisterView *)0x400100e)->priority = 3;
    bg0CopySource = G2S_GetBG0CharPtr();
    MI_CpuCopy8(bg0CopySource, G2S_GetBG3CharPtr(), 0x4000);
    bg0CopySource = G2S_GetBG0ScrPtr();
    MI_CpuCopy8(bg0CopySource, G2S_GetBG3ScrPtr(), 0x40);
    previewCharacterScratch = Mem_AllocSigned(5, 0x280);
    previewPaletteScratch = Mem_AllocSigned(5, 0x20);
top:
    MenuGraphics_StepUnitPreviewDrop();
    if (MenuGraphics_PollMirroredUnitPreviewLoads(previewCharacterScratch, previewPaletteScratch) == 0) {
        taskContext->yieldToScheduler(1);
        goto top;
    }
    Mem_FreeThunk(previewCharacterScratch);
    Mem_FreeThunk(previewPaletteScratch);
    *(vu32 *)0x04001000 = (*(vu32 *)0x04001000 & ~0xe000) | (1 << 13);
    *(vu16 *)0x04001040 = 0xff;
    *(vu16 *)0x04001044 = 0x1e;
    *(vu16 *)0x04001048 = (*(vu16 *)0x04001048 & ~0x3f) | 0xf;
    *(vu16 *)0x0400104a = (*(vu16 *)0x0400104a & ~0x3f) | 0x1f;
    previewIndex = 0;
    goto cf;
bf:
    if (gMenuGraphicsFirstUnitPreviewState[previewIndex].state == 5) {
        gMenuGraphicsFirstUnitPreviewState[previewIndex].state = 6;
        if (firstPreviewSoundPending != 0) {
            SndPlayer_Start(EventAudio_GetLoadedSoundEffectPlayer(), 2);
            firstPreviewSoundPending = 0;
        }
    }
    previewIndex++;
cf:
    if (previewIndex < 6) goto bf;
    goto c2;
b2:
    taskContext->yieldToScheduler(1);
c2:
    if (MenuGraphics_StepUnitPreviewOverlayDrop() == 0) goto b2;
    if (firstPreviewSoundPending == 0) {
        SndPlayer_Start(EventAudio_GetLoadedSoundEffectPlayer(), 3);
    }
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.previewScrollStepIndex = 0;
    goto c3;
b3:
    taskContext->yieldToScheduler(1);
c3:
    if (MenuGraphics_StepUnitPreviewScroll() != 0) goto b3;
    MI_CpuFill8(G2S_GetBG3CharPtr(), 0, 0x4000);
    MI_CpuFill8(G2S_GetBG3ScrPtr(), 0, 0x1000);
    ((volatile MenuGraphicsBgPriorityRegisterView *)0x400100e)->priority = 0;
    ((volatile Dc *)0x4001000)->m = 0;
    taskContext->yieldToScheduler(0x3c);
    if (SaveData_GetSecondaryBlockThunk()->temporaryPreviewSoundPlayerLoadEnabled) {
        EventAudio_UnloadTemporarySoundEffectArchive();
        goto c4;
b4:
    taskContext->yieldToScheduler(1);
c4:
    if (EventAudio_IsTemporarySoundEffectPlayerTaskIdle() == 0) goto b4;
    }
    gMenuGraphicsSubDisplayTransitionOffsetX.mirroredPreviewSequenceComplete = 1;
}

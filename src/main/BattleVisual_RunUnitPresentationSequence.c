#include "save_data.h"
typedef struct { u8 pad[0x18]; u32 f18; } BattleUnitPresentationInstancePrefixView;
typedef struct { u32 f0, f4; u32 f8; } Tbl;
typedef struct { BattleUnitPresentationInstancePrefixView *displayInstance; u32 completionSoundStartRequested, soundTaskComplete, fc, f10, f14, f18; } BattleUnitPresentationSharedStateWords;
typedef struct { u8 pad[8]; u32 f8; void (*yieldCallback)(s32); } BattleUnitPresentationYieldContextView;
typedef struct { u8 pad[8]; void *presentationContext; } BattleUnitPresentationChildTaskPrefixView;
extern const char gBattleVisualUnitPresentationNodeResourcePathFormatStorage[], gBattleVisualUnitPresentationImageResourcePathFormatStorage[];
extern void MI_CpuFill8(void *, u32, u32);
extern u8 *Battle_GetContext(void);
extern void BattleVisual_BeginPresentationContext(u8 *, u32, BattleUnitPresentationYieldContextView *);
extern void EventAudio_StartTemporarySoundEffectPlayerTask(void);
extern s32 EventAudio_IsTemporarySoundEffectPlayerLoaded(void);
extern u8 *Language_GetResourceCode(void);
extern void OS_SPrintf(char *, const u8 *, ...);
extern Tbl *File_ReadAllocated(char *, u32 *, BattleUnitPresentationYieldContextView *, u32);
extern u32 Graphics_CalculateDisplayPaletteBufferSize(Tbl *, Tbl *);
extern u32 Graphics_CalculateDisplayInstanceStorageSize(Tbl *, Tbl *);
extern u32 Heap_AllocById(u32, u32);
extern BattleUnitPresentationInstancePrefixView *Mem_AllocHeap5(u32);
extern void Graphics_InitializeDisplayInstance(BattleUnitPresentationInstancePrefixView *, Tbl *, Tbl *, u32, u32);
extern BattleUnitPresentationChildTaskPrefixView *Task_Create(u32, void *, u32, u32);
extern void EventAudio_RunDelayedSoundEffectTask(void);
extern void BattleVisual_DrawUnitPresentationTask(void);
extern u32 Efx_RequestUnitPresentationResource(void);
extern void Efx_ForwardHandleReadyWait(u32, BattleUnitPresentationYieldContextView *);
extern void EfxPool_CreateInstanceAndStartSequence(u32);
extern u32 EventAudio_GetLoadedSoundEffectPlayer(void);
extern void SndPlayer_Start(u32, u32);
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern void MenuGraphics_StartUnitPreviewPresentation(void);
extern s32 MenuGraphics_IsUnitPreviewPresentationInactive(void);
extern void Task_Kill(void *);
extern void Heap_FreeById(u32, void *);
extern void Mem_Free(void *);
extern void EfxPool_StartUnitPresentationClosingSequence(u32);
extern void Efx_WaitForHandleFinishedOrAbsent(u32, BattleUnitPresentationYieldContextView *);
extern void MenuGraphics_ResetUnitStripAndStopTask(void);
extern void EventAudio_UnloadTemporarySoundEffectArchive(void);
extern s32 EventAudio_IsTemporarySoundEffectPlayerTaskIdle(void);
extern void BattleVisual_RecordUnitPresentationSequenceCompletion(u32);
extern void BattleVisual_EndPresentationContext(u8 *, BattleUnitPresentationYieldContextView *, u32, u32, u32);
extern void Obj_RunMessagePromptUntilClosed(u32, s32, u32, BattleUnitPresentationYieldContextView *);
#pragma opt_lifetimes off
void BattleVisual_RunUnitPresentationSequence(BattleUnitPresentationYieldContextView *self)
{
    BattleUnitPresentationSharedStateWords sharedPresentationState;
    char resourcePath[0x40];
    u32 nodeResourceByteCount, imageResourceByteCount;
    u32 textureHeapAddress, paletteHeapAddress;
    BattleUnitPresentationChildTaskPrefixView *drawTask;
    s32 useUnitPreviewPresentation;
    u32 effectHandle;
    BattleUnitPresentationChildTaskPrefixView *r4;
    BattleUnitPresentationInstancePrefixView *displayInstance;
    Tbl *nodeResource;
    Tbl *imageResource;
    MI_CpuFill8(&sharedPresentationState, 0, 0x1c);
    sharedPresentationState.fc = (self->f8 & 1) != 0;
    sharedPresentationState.f10 = (self->f8 & 2) != 0;
    BattleVisual_BeginPresentationContext(Battle_GetContext(), 0, self);
    EventAudio_StartTemporarySoundEffectPlayerTask();
    goto c0;
b0:
    self->yieldCallback(1);
c0:
    if (EventAudio_IsTemporarySoundEffectPlayerLoaded() == 0) goto b0;
    displayInstance = 0;
    if (sharedPresentationState.fc != 0) {
        r4 = 0;
        drawTask = 0;
    } else {
        OS_SPrintf(resourcePath, (u8 *)gBattleVisualUnitPresentationNodeResourcePathFormatStorage, Language_GetResourceCode());
        nodeResource = File_ReadAllocated(resourcePath, &nodeResourceByteCount, self, 1);
        OS_SPrintf(resourcePath, (u8 *)gBattleVisualUnitPresentationImageResourcePathFormatStorage, Language_GetResourceCode());
        imageResource = File_ReadAllocated(resourcePath, &imageResourceByteCount, self, 1);
        sharedPresentationState.f18 = nodeResource->f4;
        r4 = (BattleUnitPresentationChildTaskPrefixView *)Graphics_CalculateDisplayPaletteBufferSize(nodeResource, imageResource);
        textureHeapAddress = Heap_AllocById(1, ((u16 *)imageResource)[1] << 4);
        paletteHeapAddress = Heap_AllocById(9, (u32)r4 + (((u16 *)imageResource)[3] << 4));
        r4 = (BattleUnitPresentationChildTaskPrefixView *)Graphics_CalculateDisplayInstanceStorageSize(nodeResource, imageResource);
        displayInstance = Mem_AllocHeap5((u32)r4);
        MI_CpuFill8(displayInstance, 0, (u32)r4);
        Graphics_InitializeDisplayInstance(displayInstance, nodeResource, imageResource, textureHeapAddress, paletteHeapAddress);
        sharedPresentationState.displayInstance = displayInstance;
        displayInstance->f18 = 0x1b;
        r4 = Task_Create(5, EventAudio_RunDelayedSoundEffectTask, 0x1400, 0xa9);
        drawTask = Task_Create(5, BattleVisual_DrawUnitPresentationTask, 0, 0xb5);
        r4->presentationContext = &sharedPresentationState;
        drawTask->presentationContext = &sharedPresentationState;
    }
    effectHandle = Efx_RequestUnitPresentationResource();
    Efx_ForwardHandleReadyWait(effectHandle, self);
    EfxPool_CreateInstanceAndStartSequence(effectHandle);
    SndPlayer_Start(EventAudio_GetLoadedSoundEffectPlayer(), 0);
    useUnitPreviewPresentation = SaveData_GetSecondaryBlockThunk()->controlFlags.unitPresentationRecorded == 0;
    if (useUnitPreviewPresentation) {
        MenuGraphics_StartUnitPreviewPresentation();
        do {
            self->yieldCallback(1);
        } while (MenuGraphics_IsUnitPreviewPresentationInactive() == 0);
    }
    sharedPresentationState.completionSoundStartRequested = 1;
    if (sharedPresentationState.fc == 0) {
        goto c2;
    b2:
        self->yieldCallback(1);
    c2:
        if (sharedPresentationState.soundTaskComplete == 0) goto b2;
        Task_Kill(r4);
        Task_Kill(drawTask);
        Heap_FreeById(1, &textureHeapAddress);
        Heap_FreeById(9, &paletteHeapAddress);
        Mem_Free(nodeResource);
        Mem_Free(imageResource);
    }
    if (displayInstance != 0) Mem_Free(displayInstance);
    EfxPool_StartUnitPresentationClosingSequence(effectHandle);
    Efx_WaitForHandleFinishedOrAbsent(effectHandle, self);
    if (useUnitPreviewPresentation != 0) MenuGraphics_ResetUnitStripAndStopTask();
    EventAudio_UnloadTemporarySoundEffectArchive();
    goto c3;
b3:
    self->yieldCallback(1);
c3:
    if (EventAudio_IsTemporarySoundEffectPlayerTaskIdle() == 0) goto b3;
    BattleVisual_RecordUnitPresentationSequenceCompletion(1);
    BattleVisual_EndPresentationContext(Battle_GetContext(), self, sharedPresentationState.f10, 0, 0);
    Obj_RunMessagePromptUntilClosed(0x90d1, -1, 1, self);
}

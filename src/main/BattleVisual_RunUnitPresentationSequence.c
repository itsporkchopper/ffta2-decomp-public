#include "types.h"
typedef struct { u8 pad[0x18]; u32 f18; } Obj;
typedef struct { u32 f0, f4; u32 f8; } Tbl;
typedef struct { Obj *f0; u32 f4, f8, fc, f10, f14, f18; } W;
typedef struct { u8 pad[8]; u32 f8; void (*f0c)(s32); } T;
typedef struct { u8 pad[8]; void *f8; } Tk;
typedef struct { u32 pad : 8; u32 f : 1; } B;
extern const char gBattleVisualUnitPresentationNodeResourcePathFormatStorage[], gBattleVisualUnitPresentationImageResourcePathFormatStorage[];
extern void MI_CpuFill8(void *, u32, u32);
extern u8 *Battle_GetContext(void);
extern void BattleVisual_BeginPresentationContext(u8 *, u32, T *);
extern void EventAudio_StartTemporarySoundEffectPlayerTask(void);
extern s32 EventAudio_IsTemporarySoundEffectPlayerLoaded(void);
extern u8 *Language_GetResourceCode(void);
extern void OS_SPrintf(char *, const u8 *, ...);
extern Tbl *File_ReadAllocated(char *, u32 *, T *, u32);
extern u32 Graphics_CalculateDisplayPaletteBufferSize(Tbl *, Tbl *);
extern u32 Graphics_CalculateDisplayInstanceStorageSize(Tbl *, Tbl *);
extern u32 Heap_AllocById(u32, u32);
extern Obj *Mem_AllocHeap5(u32);
extern void Graphics_InitializeDisplayInstance(Obj *, Tbl *, Tbl *, u32, u32);
extern Tk *Task_Create(u32, void *, u32, u32);
extern void EventAudio_RunDelayedSoundEffectTask(void);
extern void BattleVisual_DrawUnitPresentationTask(void);
extern u32 Efx_RequestUnitPresentationResource(void);
extern void Efx_ForwardHandleReadyWait(u32, T *);
extern void EfxPool_CreateInstanceAndStartSequence(u32);
extern u32 EventAudio_GetLoadedSoundEffectPlayer(void);
extern void SndPlayer_Start(u32, u32);
extern B *SaveData_GetSecondaryBlockThunk(void);
extern void MenuGraphics_StartUnitPreviewPresentation(void);
extern s32 MenuGraphics_IsUnitPreviewPresentationInactive(void);
extern void Task_Kill(void *);
extern void Heap_FreeById(u32, void *);
extern void Mem_Free(void *);
extern void EfxPool_StartUnitPresentationClosingSequence(u32);
extern void Efx_WaitForHandleFinishedOrAbsent(u32, T *);
extern void MenuGraphics_ResetUnitStripAndStopTask(void);
extern void EventAudio_UnloadTemporarySoundEffectArchive(void);
extern s32 EventAudio_IsTemporarySoundEffectPlayerTaskIdle(void);
extern void BattleVisual_RecordUnitPresentationSequenceCompletion(u32);
extern void BattleVisual_EndPresentationContext(u8 *, T *, u32, u32, u32);
extern void Obj_RunMessagePromptUntilClosed(u32, s32, u32, T *);
#pragma opt_lifetimes off
void BattleVisual_RunUnitPresentationSequence(T *self)
{
    W w;
    char buf[0x40];
    u32 sz1, sz2;
    u32 v1, v2;
    Tk *t2;
    s32 r8;
    u32 r11;
    Tk *r4;
    Obj *r5;
    Tbl *r6;
    Tbl *r7;
    MI_CpuFill8(&w, 0, 0x1c);
    w.fc = (self->f8 & 1) != 0;
    w.f10 = (self->f8 & 2) != 0;
    BattleVisual_BeginPresentationContext(Battle_GetContext(), 0, self);
    EventAudio_StartTemporarySoundEffectPlayerTask();
    goto c0;
b0:
    self->f0c(1);
c0:
    if (EventAudio_IsTemporarySoundEffectPlayerLoaded() == 0) goto b0;
    r5 = 0;
    if (w.fc != 0) {
        r4 = 0;
        t2 = 0;
    } else {
        OS_SPrintf(buf, (u8 *)gBattleVisualUnitPresentationNodeResourcePathFormatStorage, Language_GetResourceCode());
        r6 = File_ReadAllocated(buf, &sz1, self, 1);
        OS_SPrintf(buf, (u8 *)gBattleVisualUnitPresentationImageResourcePathFormatStorage, Language_GetResourceCode());
        r7 = File_ReadAllocated(buf, &sz2, self, 1);
        w.f18 = r6->f4;
        r4 = (Tk *)Graphics_CalculateDisplayPaletteBufferSize(r6, r7);
        v1 = Heap_AllocById(1, ((u16 *)r7)[1] << 4);
        v2 = Heap_AllocById(9, (u32)r4 + (((u16 *)r7)[3] << 4));
        r4 = (Tk *)Graphics_CalculateDisplayInstanceStorageSize(r6, r7);
        r5 = Mem_AllocHeap5((u32)r4);
        MI_CpuFill8(r5, 0, (u32)r4);
        Graphics_InitializeDisplayInstance(r5, r6, r7, v1, v2);
        w.f0 = r5;
        r5->f18 = 0x1b;
        r4 = Task_Create(5, EventAudio_RunDelayedSoundEffectTask, 0x1400, 0xa9);
        t2 = Task_Create(5, BattleVisual_DrawUnitPresentationTask, 0, 0xb5);
        r4->f8 = &w;
        t2->f8 = &w;
    }
    r11 = Efx_RequestUnitPresentationResource();
    Efx_ForwardHandleReadyWait(r11, self);
    EfxPool_CreateInstanceAndStartSequence(r11);
    SndPlayer_Start(EventAudio_GetLoadedSoundEffectPlayer(), 0);
    r8 = SaveData_GetSecondaryBlockThunk()->f == 0;
    if (r8) {
        MenuGraphics_StartUnitPreviewPresentation();
        do {
            self->f0c(1);
        } while (MenuGraphics_IsUnitPreviewPresentationInactive() == 0);
    }
    w.f4 = 1;
    if (w.fc == 0) {
        goto c2;
    b2:
        self->f0c(1);
    c2:
        if (w.f8 == 0) goto b2;
        Task_Kill(r4);
        Task_Kill(t2);
        Heap_FreeById(1, &v1);
        Heap_FreeById(9, &v2);
        Mem_Free(r6);
        Mem_Free(r7);
    }
    if (r5 != 0) Mem_Free(r5);
    EfxPool_StartUnitPresentationClosingSequence(r11);
    Efx_WaitForHandleFinishedOrAbsent(r11, self);
    if (r8 != 0) MenuGraphics_ResetUnitStripAndStopTask();
    EventAudio_UnloadTemporarySoundEffectArchive();
    goto c3;
b3:
    self->f0c(1);
c3:
    if (EventAudio_IsTemporarySoundEffectPlayerTaskIdle() == 0) goto b3;
    BattleVisual_RecordUnitPresentationSequenceCompletion(1);
    BattleVisual_EndPresentationContext(Battle_GetContext(), self, w.f10, 0, 0);
    Obj_RunMessagePromptUntilClosed(0x90d1, -1, 1, self);
}

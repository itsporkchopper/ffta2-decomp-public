#include "types.h"
typedef struct { u8 pad[0xd]; u8 st; u8 pad2[2]; s32 f10; } O;
typedef struct { u8 pad[8]; O *o; } R;
extern struct { u32 f0; R *f4; u32 f8, fc, f10, f14; } gEventMessageSegmentedTextPanelExitRequested;
extern s32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern void NNS_SndSetMasterVolume(s32 a);
extern void GXx_SetMasterBrightness_(s32 a, s32 b);
extern void EventScript_SetSceneMode(s32 a);
extern void Battle_StartWorkerPauseTask(void);
extern void EfxPool_RequestSharedResourceCleanup(void);
extern BOOL EventMessage_IsSegmentedTextPanelTaskAbsent(void);
extern s32 Battle_IsWorkerPauseTaskAbsent(void);
extern s32 EfxPool_PollSharedResourceCleanup(void);
extern void EventScript_FinalizeTaskContext(R *r);
extern void Task_Kill(R *r);
void EventScript_UpdateInputFadeOutTask(R *r)
{
    O *o = r->o;
    s32 v;
    if (o == 0) return;
    switch (o->st) {
    case 0:
        v = Pad_GetPressed();
        if (Touch_GetFlags() & 2) v = 1;
        if (v & 3) o->st = 1;
        return;
    case 1:
        o->f10 = 0x10;
        o->st = 2;
        return;
    case 2:
        NNS_SndSetMasterVolume(o->f10 * 127 / 16);
        GXx_SetMasterBrightness_(0x0400006c, o->f10 - 0x10);
        if (o->f10 > 0) {
            o->f10--;
            return;
        }
        gEventMessageSegmentedTextPanelExitRequested.f0 = 1;
        if (gEventMessageSegmentedTextPanelExitRequested.f14 != 0) {
            EventScript_SetSceneMode(0);
            o->st = 4;
            return;
        }
        Battle_StartWorkerPauseTask();
        EfxPool_RequestSharedResourceCleanup();
        o->st = 3;
        return;
    case 3:
        if (EventMessage_IsSegmentedTextPanelTaskAbsent() == 0) return;
        if (Battle_IsWorkerPauseTaskAbsent() == 0) return;
        if (EfxPool_PollSharedResourceCleanup() == 0) return;
        EventScript_SetSceneMode(0);
        o->st = 4;
        return;
    case 4:
        break;
    case 5:
        EventScript_FinalizeTaskContext(r);
        Task_Kill(r);
        gEventMessageSegmentedTextPanelExitRequested.f4 = 0;
        return;
    }
}

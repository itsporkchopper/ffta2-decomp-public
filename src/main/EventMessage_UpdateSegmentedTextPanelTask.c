#include "types.h"
typedef struct { u8 pad[0xd]; u8 st; u8 pad2[2]; u32 f10; u8 b14; u8 pad3; s16 h16; } O;
typedef struct { u8 pad[8]; O *o; } R;
extern struct { u32 f0, f4; R *f8; u32 fc, f10, f14; } gEventMessageSegmentedTextPanelExitRequested;
extern const char gEventMessageSegmentedTextPanelLayoutNameStorage[];
extern u32 EventMessage_IsSegmentedTextPanelExitRequested(void);
extern void EfxPool_BeginSharedEfxLoad(s32 a);
extern u32 UiLayout_Load(const char *a, s32 b);
extern s32 EfxPool_IsSharedEfxLoadReady(void);
extern s32 UiResource_AreLoadsComplete(void);
extern void EventMessage_CreateSegmentedTextPanel(O *o);
extern void EfxPool_CreateSharedEfxInstance(void);
extern void EventMessage_RequestSegmentedTextPanelDestroy(O *o);
extern void EfxPool_RequestSharedEfxFadeOut(void);
extern s32 EventMessage_PollSegmentedTextPanelAbsent(O *o);
extern s32 EfxPool_PollSharedEfxFadeOut(void);
extern void UiResource_FreeLoadedData(u32 a);
extern void EventScript_FinalizeTaskContext(R *r);
extern void Task_Kill(R *r);
void EventMessage_UpdateSegmentedTextPanelTask(R *r)
{
    O *o = r->o;
    if (o == 0) return;
    switch (o->st) {
    case 0:
        if (EventMessage_IsSegmentedTextPanelExitRequested() != 0) {
            o->st = 4;
            return;
        }
        EfxPool_BeginSharedEfxLoad(o->b14 + 1);
        o->f10 = UiLayout_Load(gEventMessageSegmentedTextPanelLayoutNameStorage, 2);
        o->st = 1;
        return;
    case 1:
        if (EfxPool_IsSharedEfxLoadReady() == 0) return;
        if (UiResource_AreLoadsComplete() == 0) return;
        EventMessage_CreateSegmentedTextPanel(o);
        EfxPool_CreateSharedEfxInstance();
        o->st = 2;
        return;
    case 2:
        if (o->h16 < 0x1c0) {
            o->h16++;
            if (EventMessage_IsSegmentedTextPanelExitRequested() == 0) return;
        }
        o->st = 3;
        EventMessage_RequestSegmentedTextPanelDestroy(o);
        EfxPool_RequestSharedEfxFadeOut();
        return;
    case 3:
        if (EventMessage_PollSegmentedTextPanelAbsent(o) == 0) return;
        if (EfxPool_PollSharedEfxFadeOut() != 0) o->st = 4;
        return;
    case 4:
        UiResource_FreeLoadedData(o->f10);
        EventScript_FinalizeTaskContext(r);
        Task_Kill(r);
        gEventMessageSegmentedTextPanelExitRequested.f8 = 0;
        return;
    }
}

#include "types.h"
typedef struct { u8 pad[0xc]; u8 b0c; u8 st; u8 pad2[2]; u32 f10; u16 h14; u8 b16; u8 b17; } O;
typedef struct { u8 pad[8]; O *o; } R;
typedef struct { u32 f0; u16 h4; u16 p6; u32 f8; u32 fc; u32 x[2]; } A;
extern struct { u32 f0, f4, f8, fc, f10, f14; } gEventMessageSegmentedTextPanelExitRequested;
extern s32 MsgGroup_GetLoadState(u32 a);
extern void Msg_LoadGroup(s32 a, u32 b, s32 c);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void Msg_CopyRecord(u32 a, void *b);
extern u32 Obj_CreateSideSlidingMessageWindow(void *a, void *b);
extern s32 Obj_GetStateById(u32 a);
extern void MsgGroup_Unload(u32 a);
extern void EventScript_ReleaseChoiceFaceTexture(void);
extern void EventScript_FinalizeTaskContext(R *r);
extern void Task_Kill(R *r);
void EventMessage_UpdateGroup40UnitMessageTask(R *r)
{
    O *o = r->o;
    A a;
    u32 b[4];
    s32 v;
    if (o == 0) return;
    switch (o->st) {
    case 0:
        if (MsgGroup_GetLoadState(o->f10) == 0) {
            Msg_LoadGroup(8, o->f10, 1);
            o->b0c = 1;
        }
        o->st = 1;
        return;
    case 1:
        if (MsgGroup_GetLoadState(o->f10) != 2) return;
        MI_CpuFill8(&a, 0, 0x18);
        a.fc = 0;
        MI_CpuFill8(b, 0, 0x10);
        a.f0 = o->b16;
        a.f8 = o->b17 != 0;
        if (a.f0 <= 1) a.h4 = 0x12;
        Msg_CopyRecord(o->h14, b);
        *(u32 *)((u8 *)o + 8) = Obj_CreateSideSlidingMessageWindow(&a, b);
        o->st = 2;
        return;
    case 2:
        v = Obj_GetStateById(*(u32 *)((u8 *)o + 8));
        switch (v) {
        case 6:
            if (o->b0c != 0) MsgGroup_Unload(o->f10);
            o->st = 3;
            break;
        case 7:
            break;
        }
        return;
    case 3:
        EventScript_ReleaseChoiceFaceTexture();
        EventScript_FinalizeTaskContext(r);
        Task_Kill(r);
        gEventMessageSegmentedTextPanelExitRequested.fc = 0;
        break;
    }
}

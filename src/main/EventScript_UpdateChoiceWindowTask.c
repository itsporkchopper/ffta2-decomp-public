#include "types.h"
typedef struct { u32 f0; u16 f4; u16 f6; u32 f8; u32 fc; u32 f10; u32 f14 : 1; } W;
typedef struct { u8 pad[8]; u32 f8; u8 pad2[1]; u8 fd; u8 pad3[4]; u8 f12; u8 f13; u8 f14; } O;
typedef struct { u32 pad; u32 pad2; O *o; } S;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void EventScript_SetLastWindowChoiceIndex();
extern u32 EventScript_GetMessageData(void);
extern u32 EventScript_GetSecondaryResourceSection(void);
extern void EventMessage_ReadRecord(u32 a, u32 b, u32 c, void *d);
extern u32 Obj_CreateSideSlidingMessageWindow(void *a, void *b);
extern s32 Obj_GetStateById(u32 a);
extern void Obj_GetChoiceIndexById(u32 a);
extern void EventScript_ReleaseChoiceFaceTexture(void);
extern void EventScript_FinalizeTaskContext(S *s);
void EventScript_UpdateChoiceWindowTask(S *s)
{
    O *o = s->o;
    if (o == 0) return;
    switch (o->fd) {
    case 0: {
        W w;
        u32 b[4];
        u32 t;
        MI_CpuFill8(&w, 0, 0x18);
        w.fc = 0;
        MI_CpuFill8(b, 0, 0x10);
        w.f0 = o->f12;
        w.f8 = o->f13 != 0;
        if (o->f14 != 0) w.f14 = 1;
        if (w.f0 <= 1) w.f4 = 0x12;
        EventScript_SetLastWindowChoiceIndex(0);
        t = EventScript_GetMessageData();
        EventMessage_ReadRecord(t, EventScript_GetSecondaryResourceSection(), *(u16 *)((u8 *)o + 0x10), b);
        o->f8 = Obj_CreateSideSlidingMessageWindow(&w, b);
        o->fd = 2;
        break;
    }
    case 2:
        switch (Obj_GetStateById(o->f8)) {
        case 6: o->fd = 4; break;
        case 7: Obj_GetChoiceIndexById(o->f8); EventScript_SetLastWindowChoiceIndex(); break;
        }
        break;
    case 4:
        EventScript_ReleaseChoiceFaceTexture();
        EventScript_FinalizeTaskContext(s);
        break;
    }
}

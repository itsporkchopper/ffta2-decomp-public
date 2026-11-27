#include "types.h"
#pragma opt_propagation off
typedef struct {
    u32 f0, f4, f8, fc;
    s16 f10, f12;
    u8 f14, f15, f16, f17;
    u32 f18, f1c;
    u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1;
} W;
typedef struct { u32 pad; u32 pad2; u32 f8; u8 pad3[1]; u8 fd; u8 pad4[2]; u16 f10; u16 f12; u8 f14; u8 pad5; u16 f16; } O;
typedef struct { u32 pad; u32 pad2; O *o; } S;
extern void Text_SetPrimaryArgument(u32 a);
extern void Text_SetSecondaryArgument(u32 a);
extern u32 EventScript_GetResult();
extern s32 Text_LoadInlineItemIcon(u32 a, u32 b);
extern void Text_ReleaseInlineItemIconResources(u32 a);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 EventScript_GetMessageData(void);
extern u32 EventScript_GetSecondaryResourceSection(void);
extern void EventMessage_ReadRecord(u32 a, u32 b, u32 c, void *d);
extern void Msg_CopyRecord(u32 a, void *b);
extern u32 Obj_CreateMessageWindow(void *a, void *b);
extern void Obj_RequestOpenById(s32);
extern s32 Obj_GetStateById(u32 a);
extern void Obj_DestroyById(void *p);
extern void EventScript_FinalizeTaskContext(S *s);
void EventScript_UpdateArgumentMessageWindowTask(S *s)
{
    O *o = s->o;
    if (o == 0) return;
    switch (o->fd) {
    case 0:
        if (o->f10 == 0 || o->f10 == 1 || o->f10 == 0x400) {
            if (o->f12 == 0xffff) o->f12 = EventScript_GetResult();
            o->fd = 3;
            break;
        }
        o->fd = 1;
        break;
    case 3:
        if (Text_LoadInlineItemIcon(o->f12, 0) != 0) o->fd = 1;
        break;
    case 1: {
        W w;
        u32 b[4];
        u32 one;
        u32 n = 0x909b;
        u16 k;
        k = o->f10;
        switch (k) {
        case 0:
            Text_SetPrimaryArgument(o->f12);
            Text_SetSecondaryArgument(o->f14);
            if (o->f14 != 1) n += 1;
            break;
        case 1:
            Text_SetPrimaryArgument(o->f12);
            Text_SetSecondaryArgument(o->f14);
            if (o->f14 == 1) n += 2; else n += 3;
            break;
        case 2:
            Text_SetPrimaryArgument(o->f12);
            n += 5;
            break;
        case 3:
            Text_SetPrimaryArgument(o->f12);
            n += 6;
            break;
        case 4:
            Text_SetPrimaryArgument(o->f12);
            n += 4;
            break;
        case 0x400:
            Text_SetPrimaryArgument(o->f12);
            Text_SetSecondaryArgument(o->f14);
            n = o->f16;
            break;
        }
        if (o->f10 == 0x400) {
            EventMessage_ReadRecord(EventScript_GetMessageData(), EventScript_GetSecondaryResourceSection(), n, b);
        } else {
            Msg_CopyRecord(n, b);
        }
        MI_CpuFill8(&w, 0, 0x24);
        one = 1;
        w.b3 = 1;
        w.f18 = 0;
        w.f1c = one;
        w.f10 = 0x7fff;
        w.f0 = one;
        w.f4 = 0;
        w.f8 = one;
        w.fc = 0;
        w.f12 = 0x40;
        w.b3 = 0;
        w.b5 = 1;
        { u32 id = Obj_CreateMessageWindow(&w, b);
        o->f8 = id;
        Obj_RequestOpenById(id); }
        o->fd = 2;
        break;
    }
    case 2:
        switch (Obj_GetStateById(o->f8)) {
        case 5: Obj_DestroyById(&o->f8); break;
        case 6: o->fd = 4; break;
        }
        break;
    case 4:
        Text_ReleaseInlineItemIconResources(0);
        EventScript_FinalizeTaskContext(s);
        break;
    }
}

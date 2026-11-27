#include "types.h"
typedef struct {
    u32 f0, f4, f8, fc;
    s16 f10, f12;
    u8 f14, f15, f16, f17;
    u32 f18, f1c;
    u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1;
} W;
typedef struct { u32 pad; u32 pad2; u32 f8; u8 pad3[1]; u8 fd; u8 pad4[2]; u16 f10; u8 f12, f13, f14, f15, f16, f17, f18, f19, f1a; } O;
typedef struct { u32 pad; u32 pad2; O *o; } S;
extern const char gEventScriptMessageWindowTitleLookupNameStorage[], gEventScriptMessageWindowTitleLoadNameStorage[], gEventScriptMessageWindowTitlePollNameStorage[], gEventScriptMessageWindowTitleReleaseNameStorage[];
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern s32 UiTexture_FindByName(const char *s);
extern void UiTexture_GetOrLoad(u32 a, const char *b, u32 c, u32 d);
extern s32 UiTexture_IsLoadRequestInactive();
extern void UiTexture_Release();
extern void EventScript_SetLastWindowChoiceIndex();
extern u32 EventScript_GetMessageData(void);
extern u32 EventScript_GetSecondaryResourceSection(void);
extern void EventMessage_ReadRecord(u32 a, u32 b, u32 c, void *d);
extern u32 Obj_CreateMessageWindow(void *a, void *b);
extern void Obj_RequestOpenById();
extern s32 Obj_GetStateById(u32 a);
extern void Obj_GetChoiceIndexById(u32 a);
extern void Obj_DestroyById(void *p);
extern void EventScript_FinalizeTaskContext(S *s);
void EventScript_UpdateMessageWindowTask(S *s)
{
    O *o = s->o;
    if (o == 0) return;
    switch (o->fd) {
    case 0:
        if (o->f13 != 0) {
            if (UiTexture_FindByName(gEventScriptMessageWindowTitleLookupNameStorage) == 0) {
                UiTexture_GetOrLoad(0, gEventScriptMessageWindowTitleLoadNameStorage, 2, 0);
                o->f19 = 1;
            }
        }
        if (o->f19 != 0) o->fd = 3; else o->fd = 1;
        break;
    case 3:
        UiTexture_FindByName(gEventScriptMessageWindowTitlePollNameStorage);
        if (UiTexture_IsLoadRequestInactive() != 0) o->fd = 1;
        break;
    case 1: {
        W w;
        u32 b[4];
        u32 t;
        MI_CpuFill8(&w, 0, 0x24);
        w.f0 = 1; w.f4 = 0; w.f8 = 0; w.fc = 0; w.f18 = 0; w.f1c = 1;
        w.b3 = 1;
        w.f10 = 0x7fff; w.f12 = 0x7fff;
        MI_CpuFill8(b, 0, 0x10);
        EventScript_SetLastWindowChoiceIndex(0);
        w.b3 = 0; w.b5 = 1;
        if (o->f15 != 0) {
            w.f0 = 1; w.fc = 0;
            if (o->f13 != 0) w.f18 = o->f13 + 1;
        } else {
            w.f0 = 2; w.fc = 1; w.f15 = 0x38; w.f1c = 0; w.b0 = 1; w.b1 = 1;
        }
        if (o->f18 != 0) w.b3 = 1;
        if (o->f1a != 0) w.b4 = 1;
        w.b2 = o->f17;
        if (o->f16 != 0) w.f8 = 1; else w.f8 = 0;
        w.f12 = (s8)o->f14 + 0x10;
        t = EventScript_GetMessageData();
        EventMessage_ReadRecord(t, EventScript_GetSecondaryResourceSection(), o->f10, b);
        o->f8 = Obj_CreateMessageWindow(&w, b);
        Obj_RequestOpenById();
        o->fd = 2;
        break;
    }
    case 2:
        switch (Obj_GetStateById(o->f8)) {
        case 5:
            Obj_GetChoiceIndexById(o->f8);
            EventScript_SetLastWindowChoiceIndex();
            Obj_DestroyById(&o->f8);
            break;
        case 6: o->fd = 4; break;
        }
        break;
    case 4:
        if (o->f19 != 0) {
            UiTexture_FindByName(gEventScriptMessageWindowTitleReleaseNameStorage);
            UiTexture_Release();
        }
        EventScript_FinalizeTaskContext(s);
        break;
    }
}

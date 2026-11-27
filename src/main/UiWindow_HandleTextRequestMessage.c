#include "types.h"

typedef struct {
    u8 p0[0x7c];
    u32 f7c;
    u8 f80;
    u8 p1[0x22];
    u8 fa3;
    s32 fa4;
    u32 fa8_0 : 1;
    s32 fa8_1 : 1;
    u32 fa8_2 : 3;
    s32 fa8_5 : 1;
    u32 fa8_6 : 1;
    u32 fa8_r : 25;
    u8 pac[0x24];
    u8 fd0;
    u8 pd1[0x23];
    s32 ff4;
} O;

typedef struct {
    u8 p0[0x24];
    u16 f24;
    u8 p1[2];
    u32 f28;
} D;

typedef struct {
    u32 cmd;
    D *d;
} M;

extern void UiWindow_ResetRequestState(O *o);
extern void MI_CpuCopy8(void *src, void *dst, s32 n);
extern void UiWindow_QueueTextMessageId(O *o, u16 v);
extern s32 Obj_GetStateById(s32 h);
extern void UiWindow_BeginTextRequestClose(O *o);
extern void UiWindow_FinalizeTextRequest(O *o);
extern void Obj_RequestCloseIfNeeded(s32 h);
extern void Obj_RequestCloseById(s32 h);
extern void Obj_DestroyById(s32 *h);

s32 UiWindow_HandleTextRequestMessage(O *o, M *m)
{
    D *d;
    s32 r;
    switch (m->cmd) {
    case 1:
        d = m->d;
        UiWindow_ResetRequestState(o);
        MI_CpuCopy8(d, o->pac, 0x24);
        o->fd0 = 0;
        o->ff4 = -1;
        o->f80 = 0x80;
        o->f7c = d->f28;
        o->fa8_6 = 1;
        UiWindow_QueueTextMessageId(o, d->f24);
        break;
    case 5:
        o->fa8_5 = 1;
        break;
    case 8:
        switch (o->fa3) {
        case 1:
            if (o->fa8_5) {
                r = Obj_GetStateById(o->ff4);
                if (r != 2 && r != 3) {
                    goto e1;
                }
                o->fa3 = 2;
            e1:;
            }
            break;
        case 2:
            if (o->fa8_1) {
                UiWindow_BeginTextRequestClose(o);
            }
            break;
        case 3:
            if (o->ff4 != -1) {
                r = Obj_GetStateById(o->ff4);
                if (r != 5 && r != 6) {
                    goto e2;
                }
                UiWindow_FinalizeTextRequest(o);
            e2:;
            }
            break;
        }
        break;
    case 6:
        Obj_RequestCloseIfNeeded(o->ff4);
        break;
    case 2:
        if (o->ff4 != -1) {
            Obj_RequestCloseById(o->ff4);
            Obj_DestroyById(&o->ff4);
            o->ff4 = -1;
        }
        break;
    }
    return 0;
}

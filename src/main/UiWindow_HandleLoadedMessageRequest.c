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
    s32 fa8_7 : 1;
    s32 fa8_8 : 1;
    u32 fa8_r : 23;
    u32 fac;
    u32 fb0;
    u16 fb4;
    u16 fb6;
    u16 fb8;
    u16 fba;
    u8 fbc[8];
    u8 fc4[8];
    s32 fcc;
    u8 pd0[12];
    s32 fdc;
    s32 fe0;
} O;

typedef struct {
    u8 p0[0x18];
    u32 f18;
    u32 f1c;
    u16 f20;
    u16 f22;
    u16 f24;
    u8 p1[2];
    void *f28;
    u32 f2c;
} D;

typedef struct {
    u32 cmd;
    D *d;
} M;

typedef struct {
    u8 a;
    u8 b;
    u8 pad[2];
    void *p;
} R;

extern void UiWindow_ResetRequestState(O *o);
extern void MI_CpuCopy8(void *src, void *dst, s32 n);
extern s32 ResourceLoad_Start(R *r, s32 v, O *o);
extern void UiWindow_SetLoadedRequestBorrowedText(O *o, u32 a, u32 b);
extern void UiWindow_SetLoadedRequestMessageId(O *o, u16 v);
extern void UiWindow_StartLoadedMessageRequest(O *o);
extern s32 Obj_GetStateById(s32 h);
extern void UiWindow_BeginLoadedMessageRequestClose(O *o);
extern void UiWindow_FinalizeLoadedMessageRequest(O *o);
extern void Obj_RequestCloseIfNeeded(s32 h);
extern void Obj_RequestCloseById(s32 h);
extern void Obj_DestroyById(s32 *h);
extern s32 UiWindow_IsRequestReadyToAdvance(O *o);
extern u32 Pad_GetPressed(void);
extern void UiSequence_RequestAdvance(O *o);

s32 UiWindow_HandleLoadedMessageRequest(O *o, M *m)
{
    R r;
    D *d;
    s32 s;
    switch (m->cmd) {
    case 1:
        d = m->d;
        UiWindow_ResetRequestState(o);
        o->fac = 0;
        o->fb4 = 0xffff;
        MI_CpuCopy8(d, o->fc4, 0x18);
        o->fdc = -1;
        o->f80 = 0x83;
        o->f7c = d->f2c;
        o->fb6 = d->f22;
        o->fb8 = d->f24;
        o->fba = 0;
        o->fa8_6 = 1;
        if (o->fcc != 0) {
            MI_CpuCopy8(d->f28, o->fbc, 8);
            r.a = 5;
            r.b = 0xff;
            r.p = o->fbc;
            o->fe0 = ResourceLoad_Start(&r, 1, o);
        } else {
            o->fe0 = 0;
            o->fa8_8 = 1;
        }
        if (d->f18 != 0) {
            UiWindow_SetLoadedRequestBorrowedText(o, d->f18, d->f1c);
        } else {
            UiWindow_SetLoadedRequestMessageId(o, d->f20);
        }
        break;
    case 7:
        o->fa8_8 = 1;
        break;
    case 5:
        o->fa8_5 = 1;
        break;
    case 8:
        if (o->fa8_7) {
            if (!o->fa8_8) {
                break;
            }
            UiWindow_StartLoadedMessageRequest(o);
            o->fa8_7 = 0;
        }
        switch (o->fa3) {
        case 1:
            if (o->fa8_5) {
                s = Obj_GetStateById(o->fdc);
                if (s != 2 && s != 3) {
                    goto e1;
                }
                o->fa3 = 2;
            e1:;
            }
            break;
        case 2:
            if (o->fba < o->fb8) {
                o->fba++;
            }
            if (o->fa8_1) {
                UiWindow_BeginLoadedMessageRequestClose(o);
            }
            break;
        case 3:
            if (o->fdc != -1) {
                s = Obj_GetStateById(o->fdc);
                if (s != 5 && s != 6) {
                    goto e2;
                }
                UiWindow_FinalizeLoadedMessageRequest(o);
            e2:;
            }
            break;
        }
        break;
    case 12:
        if (o->fb6 != 0) {
            if (UiWindow_IsRequestReadyToAdvance(o) != 0) {
                if (o->fba >= o->fb8) {
                    if (o->fb6 & Pad_GetPressed()) {
                        UiSequence_RequestAdvance(o);
                    }
                }
            }
        }
        break;
    case 6:
        Obj_RequestCloseIfNeeded(o->fdc);
        break;
    case 2:
        if (o->fdc != -1) {
            Obj_RequestCloseById(o->fdc);
            Obj_DestroyById(&o->fdc);
            o->fdc = -1;
        }
        break;
    }
    return 0;
}

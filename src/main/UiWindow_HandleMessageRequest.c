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
    u16 fac;
    u16 fae;
    u16 fb0;
    u16 fb2;
    u16 fb4;
    u16 fb6;
    u8 fb8[0x24];
    s32 fdc;
    s32 fe0_0 : 1;
    s32 fe0_1 : 1;
    s32 fe0_2 : 1;
    s32 fe0_r : 29;
} O;

typedef struct {
    u8 p0[0x24];
    u16 f24;
    u8 p1[2];
    u32 f28;
    u16 f2c;
    u16 f2e;
    s32 f30_0 : 1;
    s32 f30_1 : 1;
    s32 f30_2 : 1;
    s32 f30_r : 29;
} D;

typedef struct {
    u32 cmd;
    D *d;
} M;

typedef struct {
    u32 cmd;
    u32 a;
} Req;

typedef struct {
    u8 x;
    u8 y;
    u8 pad[2];
    Req q;
    u32 pad2;
    Req p;
    u32 pad3;
} L;

extern void UiWindow_ResetRequestState(O *o);
extern void MI_CpuCopy8(void *src, void *dst, s32 n);
extern s32 Obj_GetStateById(s32 h);
extern s32 Obj_GetChoiceIndexById(s32 h);
extern void UiObj_CallHandler(u32 a, void *r);
extern void UiWindow_BeginMessageRequestClose(O *o);
extern void UiWindow_FinalizeMessageRequest(O *o);
extern void Obj_RequestCloseIfNeeded(s32 h);
extern void Obj_RequestCloseById(s32 h);
extern void Obj_DestroyById(s32 *h);
extern s32 Touch_GetFlags(void);
extern void UiWindow_SetRequestMessageId(O *o, u16 v);
extern s32 UiWindow_IsRequestReadyToAdvance(O *o);
extern u32 Pad_GetPressed(void);
extern s32 Touch_GetPos(u8 *a, u8 *b);
extern void UiSequence_RequestAdvance(O *o);

s32 UiWindow_HandleMessageRequest(O *o, M *m)
{
    L l;
    D *d;
    s32 r;
    u32 v;
    switch (m->cmd) {
    case 1:
        d = m->d;
        UiWindow_ResetRequestState(o);
        o->fac = 0xffff;
        MI_CpuCopy8(d, o->fb8, 0x24);
        o->fdc = -1;
        o->f80 = 0x82;
        o->f7c = d->f28;
        o->fae = d->f2c;
        o->fb0 = d->f2e;
        o->fb2 = 0;
        o->fb4 = 0;
        o->fe0_0 = d->f30_0;
        o->fe0_1 = d->f30_1;
        o->fe0_2 = d->f30_2;
        o->fa8_6 = 1;
        if (o->fe0_0) {
            *(u32 *)(o->fb8 + 0x20) |= 2;
        }
        UiWindow_SetRequestMessageId(o, d->f24);
        break;
    case 5:
        o->fa8_5 = 1;
        break;
    case 8:
        switch (o->fa3) {
        case 1:
            if (o->fa8_5) {
                r = Obj_GetStateById(o->fdc);
                if (r == 2) {
                    o->fa3 = 2;
                    if (o->fe0_0 && o->f7c != 0) {
                        l.p.cmd = 0xf;
                        l.p.a = o->fb4;
                        UiObj_CallHandler(o->f7c, &l.p);
                    }
                }
            }
            break;
        case 2:
            if (o->fe0_2) {
                r = Obj_GetStateById(o->fdc);
                if (r == 4) {
                    o->fa3 = 3;
                }
            } else {
                if (o->fb2 < o->fb0) {
                    o->fb2++;
                }
                if (o->fa8_1) {
                    UiWindow_BeginMessageRequestClose(o);
                } else if (o->fe0_0 && o->f7c != 0) {
                    r = Obj_GetChoiceIndexById(o->fdc);
                    l.q.a = r;
                    if (r != o->fb4) {
                        o->fb4 = r;
                        l.q.cmd = 0xf;
                        UiObj_CallHandler(o->f7c, &l.q);
                    }
                    r = Obj_GetStateById(o->fdc);
                    l.q.cmd = 0;
                    switch (r) {
                    case 7:
                    case 8:
                        l.q.cmd = 0x10;
                        break;
                    case 9:
                        if (!o->fe0_1) {
                            l.q.cmd = 0x11;
                        }
                        break;
                    }
                    if (l.q.cmd != 0) {
                        UiObj_CallHandler(o->f7c, &l.q);
                        UiWindow_BeginMessageRequestClose(o);
                    }
                }
            }
            break;
        case 3:
            if (o->fdc != -1) {
                r = Obj_GetStateById(o->fdc);
                if (r != 5 && r != 6) {
                    goto e2;
                }
                UiWindow_FinalizeMessageRequest(o);
            e2:;
            }
            break;
        }
        break;
    case 12:
        if (!o->fe0_2) {
            if (o->fae != 0) {
                if (UiWindow_IsRequestReadyToAdvance(o) != 0) {
                    if (o->fb2 >= o->fb0) {
                        v = Pad_GetPressed();
                        if (Touch_GetFlags() & 2) {
                            if (Touch_GetPos(&l.y, &l.x) != 0) {
                                v = o->fae;
                            }
                        }
                        if (v & o->fae) {
                            UiSequence_RequestAdvance(o);
                        }
                    }
                }
            }
        }
        break;
    case 6:
        if (!o->fe0_0) {
            Obj_RequestCloseIfNeeded(o->fdc);
        }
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

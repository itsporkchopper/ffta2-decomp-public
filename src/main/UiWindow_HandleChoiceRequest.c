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
    u8 pac[0x4c];
    u16 ff8;
    u16 ffa;
    u8 ffc;
    u8 pfd[3];
    s32 f100;
} O;

typedef struct {
    u8 p0[0x1b];
    u8 f1b;
    u8 p1[0x30];
    u16 f4c;
    u8 f4e;
    u8 p2;
    u32 f50;
} D;

typedef struct {
    u32 cmd;
    D *d;
} M;

typedef struct {
    u32 cmd;
    u32 a;
    u32 b;
} Req;

typedef struct {
    u32 cmd;
    u32 a;
} Req2;

extern void UiWindow_ResetRequestState(O *o);
extern void MI_CpuCopy8(void *src, void *dst, s32 n);
extern s32 Obj_GetStateById(s32 h);
extern void Obj_SetCurrentById(s32 h);
extern s32 Obj_GetChoiceIndexById(s32 h);
extern void UiObj_CallHandler(u32 a, void *r);
extern void UiWindow_BeginChoiceRequestClose(O *o);
extern void UiWindow_FinalizeChoiceRequest(O *o);
extern void Obj_RequestCloseIfNeeded(s32 h);
extern void Obj_RequestCloseById(s32 h);
extern void Obj_DestroyById(s32 *h);
extern s32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32 v);
extern void Sound_PlayMenuEffect(s32 v);

s32 UiWindow_HandleChoiceRequest(O *o, M *m)
{
    Req p;
    Req q;
    D *d;
    s32 r;
    s32 h;
    switch (m->cmd) {
    case 1:
        d = m->d;
        UiWindow_ResetRequestState(o);
        MI_CpuCopy8(d, o->pac, 0x4c);
        o->ff8 = d->f4c;
        o->ffa = d->f1b;
        o->f100 = -1;
        o->ffc = d->f4e;
        o->f80 = 0x81;
        o->f7c = d->f50;
        o->fa8_6 = 1;
        break;
    case 5:
        o->fa8_5 = 1;
        break;
    case 8:
        switch (o->fa3) {
        case 1:
            if (o->fa8_5) {
                r = Obj_GetStateById(o->f100);
                if (r != 2 && r != 3) {
                    goto e1;
                }
                Obj_SetCurrentById(o->f100);
                if (o->f7c != 0) {
                    p.cmd = 0xf;
                    p.a = o->ffa;
                    UiObj_CallHandler(o->f7c, &p);
                }
                o->fa3 = 2;
            e1:;
            }
            break;
        case 2:
            if (o->fa8_1) {
                UiWindow_BeginChoiceRequestClose(o);
            } else if (o->f7c != 0) {
                h = Obj_GetChoiceIndexById(o->f100);
                q.a = h;
                q.b = 0;
                if (h != o->ffa) {
                    o->ffa = h;
                    q.cmd = 0xf;
                    UiObj_CallHandler(o->f7c, &q);
                }
                r = Obj_GetStateById(o->f100);
                if (o->ffc != 0 && r == 3) {
                    if (Touch_GetFlags() & 2) {
                        if (UiTextPanel_GetTouchStateById(o->ffc) == 3) {
                            Sound_PlayMenuEffect(4);
                            r = 9;
                        }
                    }
                }
                q.cmd = 0;
                switch (r) {
                case 9:
                    q.cmd = 0x11;
                    break;
                case 8:
                    q.b |= 1;
                case 7:
                    q.cmd = 0x10;
                    break;
                }
                if (q.cmd != 0) {
                    UiObj_CallHandler(o->f7c, &q);
                }
            }
            break;
        case 3:
            if (o->f100 != -1) {
                r = Obj_GetStateById(o->f100);
                if (r != 5 && r != 6) {
                    goto e2;
                }
                UiWindow_FinalizeChoiceRequest(o);
            e2:;
            }
            break;
        }
        break;
    case 6:
        Obj_RequestCloseIfNeeded(o->f100);
        break;
    case 2:
        if (o->f100 != -1) {
            Obj_RequestCloseById(o->f100);
            Obj_DestroyById(&o->f100);
            o->f100 = -1;
        }
        break;
    }
    return 0;
}

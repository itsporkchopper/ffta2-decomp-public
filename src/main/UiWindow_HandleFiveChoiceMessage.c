#include "types.h"

typedef struct { u8 a, b; } Pr;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
} Msg;

typedef struct {
    u8 pad[0x7c];
    u8 b7c;
    u8 pad7d;
    u16 h7e;
    void *f80;
} O;

typedef struct {
    u32 f0, f4, f8, fc;
    s16 h10, h12;
    u8 b14, b15;
    u32 f18_;
    u32 f1c;
    u32 f20;
} P;

typedef struct {
    u32 f0, f4, f8, fc, f10;
    s16 h14;
    s16 h16;
    s16 h18;
    u8 b1a, b1b;
    u8 pad1c[4];
    u32 f20;
    u32 f24;
    u8 pad28[0x48 - 0x28];
    u32 f48;
} Q;

typedef struct { u32 pad[4]; void *f10; } G1;
typedef struct { u32 pad; s32 f4; } G2;

extern G1 gUiWindows;
extern G2 gUiWindowSharedTextChoiceAndSequenceStorage;
extern const u8 gUiWindowFiveChoiceResourceLoadDescriptors[];

extern void *ResourceLoad_Start(const void *a, s32 b, void *c);
extern void ResourceLoad_RequestDestroy(void *p);
extern void UiObj_SetRect(void *o, u16 a, u16 b, s32 c, u16 d);
extern void UiObj_ShowTree(void *o);
extern void UiObj_RequestDestroy(void *o);
extern u32 Stub_ReturnZero(void *o, s32 v);
extern void UiWindow_CreateChildRequestSequenceHost(void *o, void *p);
extern u32 UiWindow_CalculateConsecutiveMessageWidth(u16 a, s32 b);
extern void MI_CpuFill8(void *p, s32 v, s32 n);

#pragma opt_propagation off
u32 UiWindow_HandleFiveChoiceMessage(O *o, Msg *m)
{
    switch (m->f0) {
    case 1:
        o->b7c = m->f4;
        o->h7e = o->b7c * 5;
        o->f80 = ResourceLoad_Start(gUiWindowFiveChoiceResourceLoadDescriptors, 2, o);
        UiObj_SetRect(o, 0, 0, 0x100, 0xc0);
        { s32 k = -1; G1 *g = &gUiWindows; G2 *h = &gUiWindowSharedTextChoiceAndSequenceStorage; g->f10 = o; h->f4 = k; }
        break;
    case 7: {
        struct { u8 n; Pr x[3]; Pr y[3]; } s;
        s.n = 0;
        s.x[s.n].a = 0;
        s.x[s.n].b = 0;
        s.y[s.n].a = 0;
        s.y[s.n].b = 0;
        s.n++;
        s.x[s.n].a = 1;
        s.x[s.n].b = 15;
        s.y[s.n].a = 1;
        s.y[s.n].b = 0;
        s.n++;
        s.x[s.n].a = 2;
        s.x[s.n].b = 15;
        s.y[s.n].a = 2;
        s.y[s.n].b = 0;
        s.n++;
        UiWindow_CreateChildRequestSequenceHost(o, &s);
        UiObj_ShowTree(o);
        break;
    }
    case 18: {
        switch (m->f4) {
        case 0: {
            P *p = (P *)m->f8;
            MI_CpuFill8(p, 0, 0x24);
            p->f0 = 1;
            p->f4 = 0;
            p->f8 = 0;
            p->fc = 0;
            p->f18_ = 0;
            p->f1c = 1;
            p->f20 |= 8;
            p->h10 = 0x7fff;
            p->h12 = 0x7fff;
            p->f4 = 0;
            p->f8 = 1;
            p->f0 = 2;
            p->b14 = 0xc8;
            p->b15 = 0x18;
            p->h12 = 8;
            p->f20 |= 6;
            return 0xb00b;
        }
        case 1: {
            Q *q = (Q *)m->f8;
            MI_CpuFill8(q, 0, 0x4c);
            q->f20 = 0;
            q->f24 = 0;
            q->f4 = 3;
            q->f8 = 3;
            q->f10 = 2;
            q->h18 = 0x90;
            q->h16 = 8;
            q->h16 += 0x18;
            q->h16 += 4;
            q->b1a = 5;
            q->b1b = 0;
            q->f48 |= 2;
            return 5;
        }
        case 2: {
            P *p = (P *)m->f8;
            u32 r;
            MI_CpuFill8(p, 0, 0x24);
            p->f0 = 1;
            p->f4 = 0;
            p->f8 = 0;
            p->fc = 0;
            p->f18_ = 0;
            p->f1c = 1;
            p->f20 |= 8;
            p->h10 = 0x7fff;
            p->h12 = 0x7fff;
            p->f8 = 1;
            p->f4 = 2;
            p->f0 = 0;
            r = UiWindow_CalculateConsecutiveMessageWidth((u16)(o->h7e + 0x42bf), 5);
            { u32 b = r & 0xff; p->b14 = r; if (b < 0xfc) p->b14 = 0xfc; }
            p->b15 = 0x38;
            p->h12 = -8;
            p->f20 |= 2;
            return o->h7e + 0xb00c;
        }
        }
        break;
    }
    case 14:
        *(u16 *)m->f8 = o->h7e + 0x42bf + m->f4;
        break;
    case 15:
        gUiWindowSharedTextChoiceAndSequenceStorage.f4 = m->f4;
        return o->h7e + 0xb00c + m->f4;
    case 16:
        gUiWindowSharedTextChoiceAndSequenceStorage.f4 = m->f4;
        UiObj_RequestDestroy(o);
        return 1;
    case 17:
        return 0;
    case 2:
        if (o->f80 != 0) {
            ResourceLoad_RequestDestroy(o->f80);
            o->f80 = 0;
        }
        gUiWindows.f10 = 0;
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}

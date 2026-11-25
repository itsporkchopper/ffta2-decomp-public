#include "types.h"

typedef struct { u32 f0; } M;

typedef struct {
    u8 pad[8];
    u32 f8;
    s16 fc;
    s16 fe;
    u16 f10;
    u16 f12;
} E;

typedef struct {
    u8 pad[0xa10];
    s32 fa10;
    u8 pad2[0x10];
    u8 fa24[8];
} G;

typedef struct { u32 f0; u32 f4; G *f8; } H;

typedef struct { s16 x; s16 y; } Pt;

typedef struct { u8 pad[4]; s16 f4; s16 f6; u16 f8; u16 fa; } P;

typedef struct {
    u8 pad0[0x1c];
    s16 f1c;
    s16 f1e;
    u8 pad1[0x24 - 0x20];
    u8 f24[0x84 - 0x24];
    u8 f84;
    u8 pad2[3];
    E *e88[8];
    E *ea8[8];
    E *fc8;
    E *fcc;
    E *fd0;
    u8 fd4[0x218 - 0xd4];
    s32 f218;
} S;

typedef struct { Pt p[4]; } Q;
typedef struct { u8 b0 : 1; } Fl;

extern H data_02132410;
extern const Q data_0211b7f8;
extern P *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern void UiObj_SetRect(S *, s32, s32, u32, u32);
extern E *UiElement_FindById(void *, u32);
extern void HitRects_Init(void *);
extern void UiObj_ConfigureTransitions(S *, Q *);
extern void UiObj_ShowTree(S *);
extern void HitRects_SetEnabled(void *, u32);
extern void HitRects_Register(void *);
extern void HitRects_Unregister(void *);
extern void UiText_SetMessage(E *, u32, u32);
extern u16 UiElement_GetLayoutRelativeX(E *);
extern void HitRects_Add(void *, s32 *, u32);
extern s32 Stub_ReturnZero(S *, u32);

s32 ItemMenu_HandleCategoryPanelEvent(S *self, M *msg)
{
    switch (msg->f0) {
    case 1: {
        P *p;
        Q q;
        u32 k = data_02132410.f4;
        if (self == 0) {
            p = 0;
        } else {
            p = UiElements_BuildFromLayout(self->f24, k, 2, self);
        }
        UiObj_SetRect(self, p->f4, p->f6, p->f8, p->fa);
        self->e88[0] = UiElement_FindById(self->f24, 0xf);
        self->ea8[0] = UiElement_FindById(self->f24, 0x10);
        self->e88[1] = UiElement_FindById(self->f24, 0x12);
        self->ea8[1] = UiElement_FindById(self->f24, 0x13);
        self->e88[2] = UiElement_FindById(self->f24, 0x15);
        self->ea8[2] = UiElement_FindById(self->f24, 0x16);
        self->e88[3] = UiElement_FindById(self->f24, 0x18);
        self->ea8[3] = UiElement_FindById(self->f24, 0x19);
        self->e88[4] = UiElement_FindById(self->f24, 0x1b);
        self->ea8[4] = UiElement_FindById(self->f24, 0x1c);
        self->e88[5] = UiElement_FindById(self->f24, 0x1e);
        self->ea8[5] = UiElement_FindById(self->f24, 0x1f);
        self->e88[6] = UiElement_FindById(self->f24, 0x21);
        self->ea8[6] = UiElement_FindById(self->f24, 0x22);
        self->e88[7] = UiElement_FindById(self->f24, 0x24);
        self->ea8[7] = UiElement_FindById(self->f24, 0x25);
        self->fc8 = UiElement_FindById(self->f24, 0x26);
        self->fcc = UiElement_FindById(self->f24, 8);
        self->fd0 = UiElement_FindById(self->f24, 9);
        HitRects_Init(self->fd4);
        self->f218 = 1;
        q = data_0211b7f8;
        UiObj_ConfigureTransitions(self, &q);
        self->f84 &= ~2;
        UiObj_ShowTree(self);
        break;
    }
    case 5:
        HitRects_SetEnabled(self->fd4, 1);
        HitRects_Register(self->fd4);
        self->f84 |= 2;
        break;
    case 8: {
        s32 i;
        E *a;
        E *b;
        u8 cnt;
        u8 n;
        s32 buf[4];
        if (((Fl *)&self->f84)->b0 != 1) break;
        self->f84 &= ~1;
        cnt = 0;
        i = 7;
        goto cond1;
    body1:
        {
            a = self->e88[i];
            b = self->ea8[i];
            if (data_02132410.f8->fa24[i] == 1) {
                a->f8 &= ~0x400000;
                b->f8 &= ~0x400000;
                goto next1;
            }
            if (i == data_02132410.f8->fa10) {
                a->f8 |= 0x400000;
                b->f8 &= ~0x400000;
                UiText_SetMessage(self->fc8, (u16)(i + 0x4656), 0);
            } else {
                a->f8 &= ~0x400000;
                b->f8 |= 0x400000;
            }
            a->fc = UiElement_GetLayoutRelativeX(self->e88[7 - cnt]);
            b->fc = UiElement_GetLayoutRelativeX(self->ea8[7 - cnt]);
            cnt++;
        }
    next1:
        i--;
    cond1:
        if (i >= 0) goto body1;
        n = 0;
        i = 0;
        goto cond2;
    body2:
        if (data_02132410.f8->fa24[i] == 0) {
            n++;
            if (self->f218 != 0) {
                E *e = self->e88[i];
                buf[0] = self->f1c + e->fc;
                buf[1] = self->f1e + e->fe;
                buf[2] = buf[0] + e->f10;
                buf[3] = buf[1] + e->f12;
                HitRects_Add(self->fd4, buf, 4);
            }
        }
        i++;
    cond2:
        if (i < 8) goto body2;
        self->f218 = 0;
        if (n <= 1) {
            self->fcc->f8 &= ~0x400000;
            self->fd0->f8 &= ~0x400000;
        } else {
            self->fcc->f8 |= 0x400000;
            self->fd0->f8 |= 0x400000;
        }
        break;
    }
    case 4:
        HitRects_SetEnabled(self->fd4, 0);
        HitRects_Unregister(self->fd4);
        self->f84 &= ~2;
        self->f84 &= ~4;
        break;
    case 6:
        self->f84 |= 4;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}

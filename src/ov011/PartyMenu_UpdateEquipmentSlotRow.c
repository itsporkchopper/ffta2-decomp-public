#include "types.h"

typedef struct {
    u8 pad0[8];
    u32 pad8 : 22;
    u32 f22 : 1;
    u32 pad23 : 4;
    u32 f27 : 1;
    u32 pad28 : 4;
    s16 hc;
    u8 pade[2];
    s16 h10;
} P;

typedef struct {
    u8 pad0[0x66];
    u16 h66;
} P6c;

typedef struct {
    u8 pad0[0x6c];
    P6c *p6c;
    u8 pad70[0x80 - 0x70];
    void *p80;
} Q;

typedef struct {
    u8 pad0[0x80];
    u8 b80;
    u8 pad81[3];
    s32 f84 : 1;
    s32 pad84 : 31;
    void *p88;
    u16 h8c;
    u8 pad8e[2];
    s32 f90 : 1;
    s32 pad90 : 31;
    u8 pad94[0x94 - 0x94];
} E;

typedef struct {
    u8 pad0[0x7c];
    void *o;
    u8 pad80[0x84 - 0x80];
    Q *q;
    u8 pad88[0x218 - 0x88];
    u8 *e218;
} Self;

extern P *UiElement_FindById(void *, s32);
extern void UiList_UpdateSelectedRowMarker(void *, s32, s32);
extern s32 UiElement_GetLayoutRelativeX(P *);
extern void UiElements_SetListRowTextYOffset(void *, s8);
extern void UiText_SetString(P *, void *, s32);
extern s32 UiColor_Get(s32);
extern void UiText_SetColor(P *, s32);
extern void UiImage_SetTexture(P *, void *);
extern void UiImage_QueueTextureUpload(P *, s32, void *, s32);
extern void UiImage_SetPaletteIndex(P *, u8);

#pragma opt_lifetimes off
s32 PartyMenu_UpdateEquipmentSlotRow(Self *self, void *x, s32 a, s32 idx) {
    E *e = (E *)(self->e218 + idx * 0x94);
    P *p;
    s32 h8;
    p = UiElement_FindById(x, 6);
    h8 = p->h10;
    p->f22 = idx != 5;
    UiList_UpdateSelectedRowMarker(self->o, a, idx);
    p = UiElement_FindById(x, 2);
    if (idx != 5) {
        p->hc = UiElement_GetLayoutRelativeX(p);
    } else {
        p->hc = UiElement_GetLayoutRelativeX(p) - h8;
    }
    p = UiElement_FindById(x, 3);
    if (idx != 5) {
        p->hc = UiElement_GetLayoutRelativeX(p);
    } else {
        p->hc = UiElement_GetLayoutRelativeX(p) - h8;
    }
    p = UiElement_FindById(x, 4);
    if (idx != 5) {
        p->hc = UiElement_GetLayoutRelativeX(p);
    } else {
        p->hc = UiElement_GetLayoutRelativeX(p) - h8;
    }
    UiElements_SetListRowTextYOffset(x, idx != 5 ? 0 : 3);
    p = UiElement_FindById(x, 5);
    UiText_SetString(p, e->p88, 0);
    p->f27 = e->f90;
    if (idx != 5) {
        p->hc = UiElement_GetLayoutRelativeX(p);
        if (self->q->p6c->h66 & (1 << idx)) {
            UiText_SetColor(p, UiColor_Get(0x2a));
        } else {
            UiText_SetColor(p, UiColor_Get(0));
        }
    } else {
        UiText_SetColor(p, UiColor_Get(0));
        p->hc = UiElement_GetLayoutRelativeX(p) - h8;
    }
    p = UiElement_FindById(x, 7);
    p->f22 = e->h8c != 0;
    if (e->f84) {
        UiImage_SetTexture(p, self->q->p80);
        UiImage_QueueTextureUpload(p, 0, e, 0x80);
        e->f84 = 0;
    }
    UiImage_SetPaletteIndex(p, e->b80);
    return 1;
}

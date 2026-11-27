#include "types.h"

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 lo : 8;
    s32 f8 : 1;
    s32 f9 : 1;
    s32 f10 : 1;
    s32 f11 : 1;
} Ent;

typedef struct {
    u32 w0;
    u32 w4;
    u32 pad8 : 22;
    u32 f22 : 1;
    u32 pad23 : 4;
    u32 f27 : 1;
} Flg;

typedef struct {
    u8 pad0[0x7c];
    u32 w7c;
    u8 pad80[0x218 - 0x80];
    Ent *e218;
} Self;

extern void UiList_UpdateSelectedRowMarker(u32, s32, s32);
extern Flg *UiElement_FindById(s32, s32);
extern void UiText_SetString(Flg *, u32, s32);
extern void UiText_SetColor(Flg *, s32);
extern s32 UiColor_Get(s32);
extern void UiElement_SetVisibleWithChildren(Flg *, u8);
extern void UiElement_SetAssociatedImageWidthPercent(Flg *, u32);

s32 PartyMenu_UpdateUnitTypeRow(Self *self, s32 p, s32 a, s32 idx) {
    Ent *e = &self->e218[idx];
    Flg *f;
    s32 r6 = e->f11;
    if (e->f8) {
        r6 = 0;
    }
    UiList_UpdateSelectedRowMarker(self->w7c, a, idx);
    f = UiElement_FindById(p, 5);
    UiText_SetString(f, e->w0, 0);
    if (e->f10) {
        UiText_SetColor(f, UiColor_Get(0x2a));
        f->f27 = 0;
    } else {
        UiText_SetColor(f, UiColor_Get(0));
        f->f27 = !e->f9;
    }
    f = UiElement_FindById(p, 7);
    UiElement_SetVisibleWithChildren(f, r6);
    if (r6) {
        UiElement_SetAssociatedImageWidthPercent(f, e->lo);
    }
    UiElement_FindById(p, 0xc)->f22 = e->f8;
    return 1;
}

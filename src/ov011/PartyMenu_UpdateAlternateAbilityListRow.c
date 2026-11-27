#include "types.h"

typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
    u32 lo : 8;
    u32 mid : 8;
    s32 f16 : 1;
    s32 f17 : 1;
    s32 f18 : 1;
} Ent;

typedef struct {
    u8 pad0[8];
    u32 pad : 22;
    u32 b22 : 1;
    u32 pad23 : 4;
    u32 b27 : 1;
} Obj;

typedef struct {
    u8 pad0[0x7c];
    void *rec;
    u8 pad80[0x218 - 0x80];
    u8 *tab;
} Self;

extern void UiList_UpdateSelectedRowMarker(void *, s32, s32);
extern Obj *UiElement_FindById(void *, s32);
extern void UiText_SetString(void *, u32, s32);
extern void UiElement_SetVisibleWithChildren(void *, u8);
extern u32 AbilityProgress_GetDisplayValue(u32);
extern void UiNumber_SetValue(void *, s32, u32);
extern void UiElement_SetDimmedWithChildren(void *, u8);
extern void UiElement_SetAssociatedImageWidthPercent(void *, u32);

s32 PartyMenu_UpdateAlternateAbilityListRow(Self *self, void *a, s32 b, s32 c) {
    Ent *e = (Ent *)(self->tab + 0x84 + c * 12);
    s32 t;
    Obj *o;
    t = e->f18;
    if (e->f16) {
        t = 0;
    }
    UiList_UpdateSelectedRowMarker(self->rec, b, c);
    o = UiElement_FindById(a, 5);
    UiText_SetString(o, e->w0, 0);
    o->b27 = e->f17;
    o = UiElement_FindById(a, 0xe);
    UiElement_SetVisibleWithChildren(o, t);
    if (t != 0) {
        UiNumber_SetValue(o, 0, AbilityProgress_GetDisplayValue(e->lo));
        UiElement_SetDimmedWithChildren(o, e->f17);
    }
    o = UiElement_FindById(a, 8);
    UiElement_SetVisibleWithChildren(o, t);
    if (t != 0) {
        UiElement_SetAssociatedImageWidthPercent(o, e->mid);
        UiElement_SetDimmedWithChildren(o, e->f17);
    }
    o = UiElement_FindById(a, 0xd);
    o->b22 = e->f16;
    o->b27 = 0;
    return 1;
}

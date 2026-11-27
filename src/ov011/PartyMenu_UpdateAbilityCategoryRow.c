#include "types.h"

typedef struct {
    u8 pad0[0x88];
    u32 w88;
    u16 h8c;
    u16 h8e;
    s32 f0 : 1;
    s32 f1 : 1;
} Ent;

typedef struct {
    u8 pad0[8];
    u32 w8;
} Obj;

typedef struct {
    u8 pad0[0x7c];
    void *rec;
    u8 pad80[0x218 - 0x80];
    Ent *tab;
} Self;

extern void UiList_UpdateSelectedRowMarker(void *, s32, s32);
extern Obj *UiElement_FindById(void *, s32);
extern void UiText_SetString(void *, u32, s32);
extern s32 UiColor_Get(s32);
extern void UiText_SetColor(void *, s32);
extern u32 UiImage_GetDescriptorTextureRectIndex(void *);
extern void UiImage_SetTextureRectIndex(void *, u32);
extern void UiImage_SetPaletteIndex(void *, s32);

s32 PartyMenu_UpdateAbilityCategoryRow(Self *self, void *a, s32 b, s32 c) {
    Ent *e = &self->tab[c];
    Obj *o;
    s32 z;
    u32 v;
    z = 0;
    UiList_UpdateSelectedRowMarker(self->rec, b, c);
    o = UiElement_FindById(a, 8);
    UiText_SetString(o, e->w88, z);
    if (e->f0 && !e->f1) {
        o->w8 |= 0x8000000;
    } else {
        o->w8 &= ~0x8000000;
    }
    if (e->f0 && e->f1) {
        UiText_SetColor(o, UiColor_Get(0x2a));
    } else {
        UiText_SetColor(o, UiColor_Get(0));
    }
    o = UiElement_FindById(a, 0xa);
    v = UiImage_GetDescriptorTextureRectIndex(o);
    switch (e->h8e) {
    case 0x63:
        v = (v + 1) & 0xff;
        break;
    case 0x64:
        v = (v + 2) & 0xff;
        z = 1;
        break;
    }
    UiImage_SetTextureRectIndex(o, v);
    UiImage_SetPaletteIndex(o, z);
    return 1;
}

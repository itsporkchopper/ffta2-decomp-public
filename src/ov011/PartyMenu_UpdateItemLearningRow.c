#include "types.h"

typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
    u32 lo : 8;
    u32 mid : 8;
    s32 b16 : 1;
    s32 b17 : 1;
    s32 b18 : 1;
} Ent;

typedef struct {
    u8 pad0[0x200];
    u8 b200;
    u8 pad201[3];
    s32 f204 : 1;
} Sub;

typedef struct {
    u8 pad0[8];
    u32 w8;
} Obj;

typedef struct {
    u8 pad0[8];
    u32 pad22 : 22;
    s32 f22 : 1;
} Obj2;

typedef struct {
    u8 pad0[0x84];
    u32 w84;
} In;

typedef struct {
    u8 pad0[0x7c];
    void *rec;
    u8 pad80[4];
    In *in;
    u8 pad88[0x218 - 0x88];
    u8 *tab;
} Self;

extern void func_020b491c(void *, s32, s32);
extern Obj *UiElement_FindById(void *, s32);
extern void UiText_SetString(void *, u32, s32);
extern void UiElement_SetVisibleWithChildren(void *, u8);
extern s32 AbilityProgress_GetDisplayValue(u32);
extern void UiNumber_SetValue(void *, s32, s32);
extern void func_020afcdc(void *, u32);
extern void func_020b0c04(void *, u32);
extern void UiImage_QueueTextureUpload(void *, s32, void *, s32);
extern void UiImage_SetPaletteIndex(void *, u32);

s32 PartyMenu_UpdateItemLearningRow(Self *self, void *a, s32 b, s32 c) {
    u8 *tab = self->tab;
    Ent *e = (Ent *)(tab + 0x6a0) + (c + 1);
    Sub *sub = (Sub *)(tab + 0x88) + c;
    s32 x = e->b18;
    Obj *o;
    if (e->b16) {
        x = 0;
    }
    func_020b491c(self->rec, b, c);
    UiText_SetString(UiElement_FindById(a, 0xc), e->w0, 0);
    o = UiElement_FindById(a, 0xd);
    UiElement_SetVisibleWithChildren(o, x);
    if (x != 0) {
        UiNumber_SetValue(o, 0, AbilityProgress_GetDisplayValue(e->lo));
    }
    o = UiElement_FindById(a, 5);
    UiElement_SetVisibleWithChildren(o, x);
    if (x != 0) {
        func_020afcdc(o, e->mid);
    }
    o = UiElement_FindById(a, 0x11);
    if (sub->f204) {
        func_020b0c04(o, self->in->w84);
        UiImage_QueueTextureUpload(o, 0, sub, 0x200);
        sub->f204 = 0;
    }
    UiImage_SetPaletteIndex(o, sub->b200);
    o->w8 |= 0x400000;
    ((Obj2 *)UiElement_FindById(a, 0x18))->f22 = e->b16;
    return 1;
}

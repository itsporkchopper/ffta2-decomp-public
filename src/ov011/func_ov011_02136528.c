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

extern void func_020b491c(void *, s32, s32);
extern Obj *UiElement_FindById(void *, s32);
extern void func_020b02dc(void *, u32, s32);
extern s32 func_020a4e88(s32);
extern void func_020b0460(void *, s32);
extern u32 func_020b0b98(void *);
extern void UiImage_SetTextureRectIndex(void *, u32);
extern void UiImage_SetPaletteIndex(void *, s32);

s32 func_ov011_02136528(Self *self, void *a, s32 b, s32 c) {
    Ent *e = &self->tab[c];
    Obj *o;
    s32 z;
    u32 v;
    z = 0;
    func_020b491c(self->rec, b, c);
    o = UiElement_FindById(a, 8);
    func_020b02dc(o, e->w88, z);
    if (e->f0 && !e->f1) {
        o->w8 |= 0x8000000;
    } else {
        o->w8 &= ~0x8000000;
    }
    if (e->f0 && e->f1) {
        func_020b0460(o, func_020a4e88(0x2a));
    } else {
        func_020b0460(o, func_020a4e88(0));
    }
    o = UiElement_FindById(a, 0xa);
    v = func_020b0b98(o);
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

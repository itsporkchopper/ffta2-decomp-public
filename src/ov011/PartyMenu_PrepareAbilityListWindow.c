#include "types.h"

typedef struct {
    u8 pad0[0xb9];
    s8 b9;
} Rec;

typedef struct {
    u8 pad0[0x5ec];
    u16 h5ec;
    u8 pad5ee[0x5f4 - 0x5ee];
    u32 w5f4;
    u32 w5f8;
    u32 w5fc;
    u16 h600;
} In;

typedef struct {
    u8 pad0[8];
    u32 w8;
} Obj;

typedef struct {
    u8 pad0[0x1c];
    s16 h1c;
    u16 h1e;
    u16 h20;
    u16 h22;
    u8 x24[0x7c - 0x24];
    Rec *rec;
    u8 pad80[4];
    In *in;
    u8 x88[0x204 - 0x88];
    u32 w204;
    u32 w208;
    u8 pad20c[0x214 - 0x20c];
    u32 w214;
    u8 pad218[4];
    s32 pad0f : 20;
    s32 f20 : 1;
} Self;

extern u8 *PartyMenu_GetSelectedEntry(Self *);
extern s32 func_0208ac10(void);
extern Obj *UiElement_FindById(void *, s32);
extern void func_ov011_021346bc(Self *, s32);
extern void PartyMenu_BuildAbilityGroupChoices(Self *);
extern u8 PartyMenu_GetAbilityGroupSelector(Self *);
extern u32 PartyMenu_BuildAbilityRows(Self *, u8, u16 *, u32 *);
extern void UiList_ConfigureGrid(void *, s32, s16, s32);
extern void func_020b3be0(void *, s32, s32, s32);
extern u32 Msg_GetString(u16, s32, s32);
extern void UiText_SetString(void *, u32, s32);
extern u8 func_020b0b98(void *);
extern void UiImage_SetTextureRectIndex(void *, u8);
extern void UiImage_SetPaletteIndex(void *, u8);
extern s32 func_020e0ea0(s32);
extern void UiObj_SetRect(void *, s16, s16, u16, u16);
extern void UiList_RebuildHitRects(void *, void *, s32, s32);
extern void PartyMenu_ShowAbilityListMessagePanel(Self *);

#pragma opt_lifetimes off
s32 PartyMenu_PrepareAbilityListWindow(Self *self) {
    In *in;
    u16 out;
    Rec *r;
    u32 r4;
    u8 r5;
    u8 v;
    Obj *o;
    u32 n;
    u32 fl;
    PartyMenu_GetSelectedEntry(self);
    out = 0;
    if (func_0208ac10() == 3 || func_0208ac10() == 6) {
        UiElement_FindById(self->x24, 0x20)->w8 |= 0x40000000;
    }
    in = self->in;
    if (in->h5ec == 0x10) {
        in->h600 = 5;
        if (self->rec != 0) {
            self->rec->b9 = -1;
        }
    } else {
        in->h600 = 4;
        if (self->rec != 0) {
            self->rec->b9 = 1;
        }
    }
    if (self->w208 == 0x65) {
        self->in->w5f4 = 1;
        self->in->w5f8 = self->w204;
        self->in->h600 = 0x11;
        if (self->rec != 0) {
            self->rec->b9 = -1;
        }
    }
    fl = *(u32 *)((u8 *)self + 0x21c);
    fl &= ~0x400;
    fl |= 0x200000;
    *(u32 *)((u8 *)self + 0x21c) = fl;
    func_ov011_021346bc(self, 0x384);
    PartyMenu_BuildAbilityGroupChoices(self);
    self->w214 = 0;
    n = PartyMenu_BuildAbilityRows(self, PartyMenu_GetAbilityGroupSelector(self), &out, &self->w214);
    UiList_ConfigureGrid(self->rec, *(s16 *)((u8 *)self->rec + 0x9e), (u16)n, 0);
    if (self->in->h5ec == 0x10) {
        func_020b3be0(self->rec, 0, self->w214, 0);
    }
    r4 = 0;
    r5 = r4;
    if (self->w208 == 0x65 || func_0208ac10() == 3 || func_0208ac10() == 6 || func_0208ac10() == 1 || func_0208ac10() == 2) {
        r4 = 1;
    }
    self->f20 = r4;
    r4 != 0 ? (o = UiElement_FindById(self->x24, 0x15)) : (o = UiElement_FindById(self->x24, 0x10));
    UiText_SetString(o, Msg_GetString(out, 0, 0), 0);
    r4 != 0 ? (o = UiElement_FindById(self->x24, 0x14)) : (o = UiElement_FindById(self->x24, 0xf));
    v = func_020b0b98(o);
    switch (self->w208) {
    case 0x63:
        v = (v + 1) & 0xff;
        break;
    case 0x64:
        v = (v + 2) & 0xff;
        r5 = 1;
        break;
    }
    UiImage_SetTextureRectIndex(o, v);
    UiImage_SetPaletteIndex(o, r5);
    {
        u16 h22 = self->h22;
        s16 y = func_020e0ea0(0) - h22 - 1;
        UiObj_SetRect(self, self->h1c, y, self->h20, h22);
    }
    UiList_RebuildHitRects(self->rec, self->x88, 0xffff, 0);
    PartyMenu_ShowAbilityListMessagePanel(self);
    return 0;
}

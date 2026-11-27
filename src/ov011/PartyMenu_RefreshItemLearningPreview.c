#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#include "types.h"

typedef struct {
    u8 pad0[0x8];
    u32 w8;
} Obj;

typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
    u32 lo : 8;
    u32 mid : 8;
    u32 b16 : 1;
    u32 b17 : 1;
    u32 b18 : 1;
} Ent;

typedef struct {
    u8 pad0[0x200];
    u8 b200 : 8;
    u8 pad201[3];
    u32 f204 : 1;
    u8 pad208[0x208 - 0x208];
} Sub;

typedef struct {
    u8 pad0[0x80];
    u8 b80 : 8;
    u8 pad81[0x88 - 0x81];
} Tab;

typedef struct {
    u8 pad0[0x9e];
    s16 h9e;
} Rec;

typedef struct {
    u8 pad0[0x80];
    void *w80;
    u8 pad84[0x5f4 - 0x84];
    u32 w5f4;
    u8 pad5f8[4];
    s32 w5fc;
    u16 h600;
} In;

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
    s32 w20c;
    u8 pad210[0x218 - 0x210];
    u8 *tab;
    u32 fl;
} Self;

extern s32 PartyMenu_GetEntryMode(void);
extern void UiTextPanel_SetGroupOffset(s32, s32, s32);
extern void PartyMenu_EnsureAndClearWindowStorage(Self *, s32);
extern Obj *UiElement_FindById(void *, s32);
extern void PartyMenu_ShowSharedMessagePanelIfNeeded(Self *);
extern void UiTextPanel_SetPaletteFlashEnabledById(s32, s32);
extern u32 Msg_GetString(u16, s32, s32);
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex(void *, u32);
extern u8 *PartyMenu_GetSelectedEntry(Self *);
extern s32 ItemAbility_BuildLearningRows(u8 *, u32, s32, u8 *);
extern u32 _u32_div_f(u32, u32);
extern void MI_CpuFill8(void *, s32, s32);
extern void JobLabel_CopyTexture(void *, u32);
extern void UiList_ConfigureGrid(void *, s32, s16, s32);
extern void UiImage_SetTexture(void *, void *);
extern void UiImage_QueueTextureUpload(void *, s32, void *, s32);
extern void UiImage_SetPaletteIndex(void *, u32);
extern void UiText_SetString(void *, u32, s32);
extern s32 UiTextPanel_GetMinimumGroupY(s32);
extern void UiObj_SetRect(void *, s16, s16, u16, u16);
extern void UiList_RebuildHitRects(void *, void *, s32, s32);

s32 PartyMenu_RefreshItemLearningPreview(Self *self) {
    u8 *tab;
    Ent *e;
    Sub *sub;
    s32 i;
    u8 *o;
    s32 n;
    s32 off;
    void *p;
    u16 h;
    u32 v;
    u16 r4;
    if (PartyMenu_GetEntryMode() == 5) {
        UiTextPanel_SetGroupOffset(0, 0, 0);
    }
    PartyMenu_EnsureAndClearWindowStorage(self, 0x6f4);
    if (PartyMenu_GetEntryMode() == 3 || PartyMenu_GetEntryMode() == 6) {
        UiElement_FindById(self->x24, 0x22)->w8 |= 0x40000000;
    }
    if (self->w20c != -1) {
        self->in->w5f4 = self->w204;
        self->in->w5fc = -1;
        self->in->h600 = self->w20c;
        PartyMenu_ShowSharedMessagePanelIfNeeded(self);
        UiTextPanel_SetPaletteFlashEnabledById(0x20, 0);
    } else {
        self->in->h600 = 2;
    }
    self->fl &= ~0x400;
    tab = self->tab;
    e = (Ent *)(tab + 0x6a0);
    e->h4 = self->w208;
    e->w0 = Msg_GetString(e->h4 + 0x2af8, 0, 0);
    ((Tab *)tab)->b80 = ItemIcon_CopyTextureAndGetPaletteIndex(tab, e->h4);
    o = PartyMenu_GetSelectedEntry(self);
    if (self->in->h600 == 0x12 || self->in->h600 == 0x13 || self->in->h600 == 0x16) {
        o = 0;
    }
    n = ItemAbility_BuildLearningRows(o, e->h4, 3, tab + 0x6d0);
    e = (Ent *)(tab + 0x6ac);
    i = 0;
    goto cond;
body: {
        off = i * 12;
        h = *(u16 *)(tab + off + 0x6d4);
        e->h4 = h;
        e->w0 = Msg_GetString(h + 0xbb8, 0, 0);
        e->lo = *(u8 *)(tab + off + 0x6da);
        if (o == 0) {
            if (*(u8 *)(tab + off + 0x6d7) == 0) {
                e->b18 = 1;
            }
            v = 0;
        } else {
            e->b18 = *(u8 *)(tab + off + 0x6d8) != 0;
            v = *(u8 *)(tab + off + 0x6db);
        }
        if (v & 0x80) {
            e->b16 = 1;
            e->mid = 100;
        } else {
            e->mid = _u32_div_f((v & 0x7f) * 100, e->lo);
        }
        sub = (Sub *)(tab + 0x88) + i;
        sub->f204 = 1;
        sub->b200 = 0;
        MI_CpuFill8(sub, 0, 0x200);
        if (*(u8 *)(tab + off + 0x6d7) == 0) {
            JobLabel_CopyTexture(sub, *(u8 *)(tab + off + 0x6d9));
        }
        i++;
        e++;
    }
cond:
    if (i < n) goto body;
    UiList_ConfigureGrid(self->rec, self->rec->h9e, n, 0);
    p = UiElement_FindById(self->x24, 0x13);
    UiImage_SetTexture(p, self->in->w80);
    UiImage_QueueTextureUpload(p, 0, tab, 0x80);
    UiImage_SetPaletteIndex(p, ((Tab *)tab)->b80);
    UiText_SetString(UiElement_FindById(self->x24, 0x14), *(u32 *)(tab + 0x6a0), 0);
    r4 = self->h22;
    UiObj_SetRect(self, self->h1c, UiTextPanel_GetMinimumGroupY(0) - r4 - 1, self->h20, r4);
    UiList_RebuildHitRects(self->rec, self->x88, 0xffff, 0);
    return 0;
}

#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset
#pragma opt_common_subs reset

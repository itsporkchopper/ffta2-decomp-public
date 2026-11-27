#include "types.h"

typedef struct {
    u8 pad0[0xae];
    u16 hae;
    u8 padb0[0xc4 - 0xb0];
    u32 fl;
} Obj7;

typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
    s16 h8;
    s8 ba;
    s8 bb;
    u32 wc;
    u32 w10;
    u32 w14;
    u32 w18;
    u32 w1c;
    u32 w20;
    u32 w24;
    u32 w28;
    u32 w2c;
} Cfg;

typedef struct {
    u8 pad0[0x24];
    u8 x24[0x7c - 0x24];
    Obj7 *o7c;
    u16 *p80;
    u32 w84;
    u8 x88[0x1d8 - 0x88];
    u32 w1d8;
    u32 w1dc;
    u32 w1e0;
    u32 w1e4;
    u32 w1e8;
    u32 w1ec;
    u32 w1f0;
    s32 w1f4;
    u8 pad1f8[4];
    u8 b1fc;
    u8 pad1fd[0x21c - 0x1fd];
    s32 pad0f : 19;
    s32 f19 : 1;
} Self;

extern const u32 gPartyMenuWindowTransitionPresets[];
extern void UiElements_SetTextBufferSlotBlockCount(void *, s32);
extern u16 *UiElements_BuildFromLayout(void *, u32, u16, void *);
extern void UiObj_SetRect(void *, s16, s16, u16, u16);
extern u8 *UiElement_FindById(void *, u16);
extern void UiList_InitHitRects(void *, void *, s32, s32);
extern void UiObj_SetHitTestEnabled(void *, s32);
extern void UiList_SetItemDrawCallback(void *, u32);
extern void UiObj_ConfigureTransitions(void *, u32);

static inline u16 *getr(Self *self, u32 wc, u16 h4) {
    if (self == 0) {
        return 0;
    }
    return UiElements_BuildFromLayout(self->x24, wc, h4, self);
}

void PartyMenu_InitConfiguredWindow(Self *self, u32 *msg) {
    Cfg *cfg = (Cfg *)msg[1];
    u16 *r;
    self->w84 = cfg->w0;
    self->w1d8 = cfg->w10;
    self->w1e0 = cfg->w18;
    self->w1e4 = cfg->w1c;
    self->w1dc = cfg->w14;
    self->w1e8 = cfg->w20;
    self->w1ec = cfg->w24;
    self->w1f0 = cfg->w28;
    self->f19 = cfg->bb;
    if (self != 0) {
        UiElements_SetTextBufferSlotBlockCount(self->x24, 0);
    }
    self->w1f4 = -1;
    self->p80 = getr(self, cfg->wc, cfg->h4);
    r = self->p80;
    UiObj_SetRect(self, r[2], r[3], r[4], r[5]);
    if (cfg->h6 != 0xffff) {
        self->o7c = (Obj7 *)*(u32 *)(UiElement_FindById(self->x24, cfg->h6) + 0x14);
        if (cfg->h6 == 0xb) {
            Obj7 *o = self->o7c;
            if (o != 0) {
                o->fl &= ~3;
                o->hae = 4;
            }
        }
        UiList_InitHitRects(self->o7c, self->x88, 0xffff, 0);
        if (cfg->ba != 0 && self->o7c != 0) {
            self->o7c->fl |= 0x400;
        }
        UiObj_SetHitTestEnabled(self->o7c, 0);
        self->b1fc = 6;
        if (cfg->w2c != 0) {
            UiList_SetItemDrawCallback(self->o7c, cfg->w2c);
        }
    }
    UiObj_ConfigureTransitions(self, gPartyMenuWindowTransitionPresets[cfg->h8]);
}

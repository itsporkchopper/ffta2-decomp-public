#include "types.h"

typedef struct {
    u8 pad0[0x620];
    s32 f0 : 1;
} Rec;

typedef struct {
    u8 pad0[4];
    u16 h4;
} Ent;

typedef struct {
    u8 pad0[8];
    u32 w8;
} Obj;

typedef struct {
    u8 pad0[0x84];
    Rec *rec;
    u8 pad88[0x1fc - 0x88];
    s8 b1fc;
    u8 pad1fd[0x218 - 0x1fd];
    u8 *tab;
} Self;

typedef struct {
    u32 w0;
    u32 w4;
    s32 w8;
} Arg;

extern s32 HelpWindow_IsClosed(void);
extern u8 PartyMenu_ProcessHelpWindowRequest(Rec *, s32, u32, s32, s32);
extern s32 PartyMenu_GetEntryMode(void);
extern Obj *UiElement_FindById(void *, s32);

s32 PartyMenu_UpdateAbilitySlotHelp(Self *self, Arg *arg) {
    Ent *e = (Ent *)(self->tab + 0x84 + arg->w8 * 12);
    s32 r = 1;
    if (arg->w4 != 0x8003) {
        r = 0;
    }
    if (self->rec->f0) {
        if (HelpWindow_IsClosed() != 0) {
            r = 1;
        }
    }
    self->b1fc = PartyMenu_ProcessHelpWindowRequest(self->rec, 0xf, e->h4, r, 0);
    if (PartyMenu_GetEntryMode() == 3) {
        Obj *a = UiElement_FindById((u8 *)self + 0x24, 0x15);
        Obj *b = UiElement_FindById((u8 *)self + 0x24, 0x14);
        Obj *c = UiElement_FindById((u8 *)self + 0x24, 0x13);
        if (self->b1fc == 3) {
            a->w8 &= ~0x400000;
            b->w8 &= ~0x400000;
            c->w8 &= ~0x400000;
        } else {
            a->w8 |= 0x400000;
            b->w8 |= 0x400000;
            c->w8 |= 0x400000;
        }
    }
    return self->b1fc;
}

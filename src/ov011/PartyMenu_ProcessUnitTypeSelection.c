#include "types.h"

typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
    u32 w8;
    u32 pct : 8;
    u32 f8 : 1;
    s32 f9 : 1;
    u32 f10 : 1;
    u32 f11 : 1;
    s32 f12 : 1;
    s32 f13 : 1;
    u32 f14 : 1;
    u32 f15 : 1;
    u32 f16 : 1;
    s32 f17 : 1;
    u32 rest : 14;
} Item;

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
} Msg;

typedef struct {
    u16 h600;
    u8 b602;
    u8 b603;
    u8 pad604[9];
    u8 b60d;
    u8 pad60e[5];
    s8 b613;
    u16 h614[3];
} Tail;

typedef struct {
    u8 pad0[0x600];
    Tail t;
} Big;

typedef struct {
    u8 pad0[0x84];
    Big *p84;
    u8 pad88[0x218 - 0x88];
    Item *p218;
} Self;

extern void HelpWindow_RequestClose(void);
extern void PartyMenu_BeginLinkedWindowHide(Self *);

s32 PartyMenu_ProcessUnitTypeSelection(Self *self, Msg *msg) {
    Item *it = self->p218 + msg->w8;
    if (it->f9) {
    HelpWindow_RequestClose();
    self->p84->t.h600 = 6;
    self->p84->t.b613 = 0;
    self->p84->t.h614[0] = 0xffff;
    self->p84->t.h614[1] = 0xffff;
    self->p84->t.h614[2] = 0xffff;
    self->p84->t.b603 = 0x25;
    if (!it->f12 && !it->f17) {
        self->p84->t.h614[self->p84->t.b613] = 0xcb29;
        self->p84->t.b613 = self->p84->t.b613 + 1;
        self->p84->t.b603 = 0x17;
    }
    if (it->f13) {
        self->p84->t.h614[self->p84->t.b613] = 0xcb2f;
        self->p84->t.b613 = self->p84->t.b613 + 1;
        self->p84->t.b603 = 0x17;
    }
    if (it->f17) {
        self->p84->t.h614[self->p84->t.b613] = 0xcba1;
        self->p84->t.b613 = self->p84->t.b613 + 1;
        self->p84->t.b603 = 0x17;
    }
    self->p84->t.b60d = it->h4;
    PartyMenu_BeginLinkedWindowHide(self);
    return 0;
    }
    return 1;
}

#include "types.h"

typedef struct {
    u8 pad0[0x6c];
    u32 **p6c;
    u8 pad70[0x5ec - 0x70];
    u16 hec;
    u8 pad5ee[0x5f4 - 0x5ee];
    s32 w5f4;
    s32 w5f8;
    s32 w5fc;
    u16 h600;
} Q;

typedef struct {
    u8 pad0[0x8c];
    u16 h8c;
    u8 pad8e[0x90 - 0x8e];
    s32 f90 : 1;
    u8 pad94[0x94 - 0x94];
} E;

typedef struct {
    u8 pad0[0xb9];
    u8 bb9;
    u8 bba;
} O;

typedef struct {
    u8 pad0[0x7c];
    O *o;
    u8 pad80[0x84 - 0x80];
    Q *q;
    u8 pad88[0x212 - 0x88];
    u16 h212;
    u8 pad214[0x218 - 0x214];
    E *e218;
    u32 fl;
} Self;

extern s32 PartyMenu_CanOpenEquipmentSelection(Self *);
extern void PartyMenu_BeginLinkedWindowHide(Self *);
extern void HelpWindow_RequestClose(void);
extern void UiWindow_HideSharedMessageWindow(s32);
extern void *Unit_GetProperty(u32 *, s32);
extern void Text_SetPrimaryArgument(void *);
extern void *PartyMenu_GetSelectedEntry(Self *);
extern u32 ItemMenu_CountEquipmentCandidates(void *, s32);
extern void UiWindow_RequestDefaultNumericWindowClose(void);
extern void UiWindow_RequestComparisonNumberClose(void);

s32 PartyMenu_ProcessEquipmentSlotSelection(Self *self, u32 *msg) {
    s32 idx = msg[2];
    E *e = &self->e218[idx];
    self->q->w5f4 = idx;
    switch (self->q->hec) {
    case 3:
        if (msg[2] == 5) {
            if (self->o != 0) {
                self->o->bba = 0xb;
            }
            self->h212 = 0xcba0;
            return -1;
        }
        if (PartyMenu_CanOpenEquipmentSelection(self) == 0) {
            return 1;
        }
        if (self->o != 0) {
            self->o->bb9 = 1;
        }
        self->q->w5f8 = 0;
        self->q->h600 = 0xe;
        self->fl &= ~0x200;
        HelpWindow_RequestClose();
        PartyMenu_BeginLinkedWindowHide(self);
        UiWindow_HideSharedMessageWindow(0);
        return 0;
    case 2:
        if (e->h8c == 0) {
            break;
        }
        self->q->w5f8 = e->h8c;
        self->q->w5fc = -1;
        self->q->h600 = 0xd;
        self->fl &= ~0x400;
        PartyMenu_BeginLinkedWindowHide(self);
        UiWindow_HideSharedMessageWindow(0);
        return 0;
    case 0x14:
        if (self->o != 0) {
            self->o->bb9 = 1;
        }
        if (self->o != 0) {
            self->o->bba = 0xa;
        }
        idx = msg[2];
        if (idx == 5) {
            if (!e->f90) {
                Text_SetPrimaryArgument(Unit_GetProperty(*self->q->p6c, 9));
                if (self->o != 0) {
                    self->o->bba = 0xb;
                }
                self->h212 = 0xcb74;
                return -1;
            }
            return 1;
        }
        if (ItemMenu_CountEquipmentCandidates(PartyMenu_GetSelectedEntry(self), (u8)idx) < 1) {
            return 1;
        }
        self->q->w5f8 = 0;
        self->q->h600 = 0x15;
        self->fl &= ~0x200;
        HelpWindow_RequestClose();
        UiWindow_RequestDefaultNumericWindowClose();
        UiWindow_RequestComparisonNumberClose();
        PartyMenu_BeginLinkedWindowHide(self);
        UiWindow_HideSharedMessageWindow(0);
        return 0;
    }
    return 1;
}

#include "types.h"

typedef struct {
    u8 pad0[0x5ec];
    u16 hec;
    u8 pad5ee[0x5f4 - 0x5ee];
    s32 w5f4;
    s32 w5f8;
    u8 pad5fc[0x600 - 0x5fc];
    u16 h600;
} Q;

typedef struct {
    u8 pad0[0x8c];
    u16 h8c;
    u16 h8e;
    u8 pad90[0x94 - 0x90];
} E;

typedef struct {
    u8 pad0[0x9e];
    s16 h9e;
    s16 ha0;
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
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

extern void *PartyMenu_GetSelectedEntry(Self *);
extern u32 Unit_GetProperty(void *, s32);
extern s32 SaveData_GetFlag(s32);
extern void SaveData_SetFlag(s32, s32);
extern void PartyMenu_OpenConfiguredMessageWindow(Self *);
extern void PartyMenu_BeginLinkedWindowHide(Self *);
extern void UiWindow_HideSharedMessageWindow(s32);

s32 PartyMenu_ProcessAbilityCategorySelection(Self *self) {
    E *e;
    s32 t;
    if (self->o == 0) {
        t = 0;
    } else {
        t = self->o->ha8 + self->o->ha2 + self->o->h9e * (self->o->ha6 + self->o->ha4);
    }
    e = &self->e218[t];
    if (self->o == 0) {
        t = 0;
    } else {
        t = self->o->ha8 + self->o->ha2 + self->o->h9e * (self->o->ha6 + self->o->ha4);
    }
    self->q->w5f4 = t;
    if (self->q->hec == 5) {
        switch (e->h8e) {
        case 0x61:
            self->q->w5f8 = Unit_GetProperty(PartyMenu_GetSelectedEntry(self), 0xb);
            self->q->h600 = 0x11;
            self->fl &= ~0x200;
            self->fl &= ~0x400;
            if (SaveData_GetFlag(0x47) == 0) {
                SaveData_SetFlag(0x47, 1);
                self->h212 = 0xcb80;
                PartyMenu_OpenConfiguredMessageWindow(self);
                return 0;
            }
            PartyMenu_BeginLinkedWindowHide(self);
            UiWindow_HideSharedMessageWindow(0);
            return 0;
        case 0x63:
            self->q->w5f8 = e->h8e;
            self->q->h600 = 0x10;
            self->fl &= ~0x400;
            if (SaveData_GetFlag(0x48) == 0) {
                SaveData_SetFlag(0x48, 1);
                self->h212 = 0xcb81;
                PartyMenu_OpenConfiguredMessageWindow(self);
                return 0;
            }
            PartyMenu_BeginLinkedWindowHide(self);
            UiWindow_HideSharedMessageWindow(0);
            return 0;
        case 0x64:
            self->q->w5f8 = e->h8e;
            self->q->h600 = 0x10;
            self->fl &= ~0x400;
            if (SaveData_GetFlag(0x49) == 0) {
                SaveData_SetFlag(0x49, 1);
                self->h212 = 0xcb82;
                PartyMenu_OpenConfiguredMessageWindow(self);
                return 0;
            }
            PartyMenu_BeginLinkedWindowHide(self);
            UiWindow_HideSharedMessageWindow(0);
            return 0;
        default:
            return 1;
        }
    }
    if (e->h8c == 0) {
        if (e->h8e != 0x63 && e->h8e != 0x64) {
            goto ret1;
        }
    }
    self->q->w5f8 = e->h8e;
    self->q->h600 = 0xf;
    self->fl &= ~0x400;
    PartyMenu_BeginLinkedWindowHide(self);
    UiWindow_HideSharedMessageWindow(0);
    return 0;
ret1:
    return 1;
}

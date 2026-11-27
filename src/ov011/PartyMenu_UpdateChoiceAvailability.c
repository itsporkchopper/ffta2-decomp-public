#include "types.h"

typedef struct {
    u8 pad0[0x6c];
    u32 *w6c;
    u32 *w70;
    u32 *w74;
    u8 pad78[0xcc - 0x78];
    void *wcc;
} Self;

extern s32 PartyMenu_GetEntryMode(void);
extern void *Obj_FindItemIndexById(void *, s32);
extern u32 Unit_GetProperty(u32, s32);
extern void Obj_DisableChoiceById(void *, void *);
extern void Obj_EnableChoiceById(void *, void *);

#pragma opt_lifetimes off
static inline BOOL chk(u32 r, s32 n, u32 m) {
    return (Unit_GetProperty(r, n) & m) != 0;
}

static inline BOOL chk4(u32 r) {
    return Unit_GetProperty(r, 4) != 0;
}

void PartyMenu_UpdateChoiceAvailability(Self *self) {
    u32 r7;
    void *b;
    void *c4;
    void *a;
    void *c3;
    void *c5;
    void *c;
    void *a2;
    void *c2;
    r7 = *self->w6c;
    if ((s32)self->wcc == -1) return;
    switch (PartyMenu_GetEntryMode()) {
    case 0:
        c = Obj_FindItemIndexById(self->wcc, 3);
        b = Obj_FindItemIndexById(self->wcc, 5);
        c4 = Obj_FindItemIndexById(self->wcc, 6);
        if (chk(r7, 8, 0x200)) {
            Obj_DisableChoiceById(self->wcc, c);
            Obj_DisableChoiceById(self->wcc, b);
            Obj_DisableChoiceById(self->wcc, c4);
        } else {
            Obj_EnableChoiceById(self->wcc, c);
            Obj_EnableChoiceById(self->wcc, b);
            Obj_EnableChoiceById(self->wcc, c4);
        }
        a = Obj_FindItemIndexById(self->wcc, 8);
        if (chk4(r7)) {
            Obj_DisableChoiceById(self->wcc, a);
        } else {
            Obj_EnableChoiceById(self->wcc, a);
        }
        return;
    case 4:
        c3 = Obj_FindItemIndexById(self->wcc, 3);
        c2 = Obj_FindItemIndexById(self->wcc, 5);
        a2 = Obj_FindItemIndexById(self->wcc, 6);
        if (chk(r7, 8, 0x200)) {
            Obj_DisableChoiceById(self->wcc, c3);
            Obj_DisableChoiceById(self->wcc, c2);
            Obj_DisableChoiceById(self->wcc, a2);
        } else {
            Obj_EnableChoiceById(self->wcc, c3);
            Obj_EnableChoiceById(self->wcc, c2);
            Obj_EnableChoiceById(self->wcc, a2);
        }
        return;
    case 1:
        c5 = Obj_FindItemIndexById(self->wcc, 0xb);
        if (chk4(r7)) {
            Obj_DisableChoiceById(self->wcc, c5);
        } else {
            Obj_EnableChoiceById(self->wcc, c5);
        }
        return;
    case 2:
        c = Obj_FindItemIndexById(self->wcc, 0xc);
        c2 = Obj_FindItemIndexById(self->wcc, 0xb);
        if (self->w6c == self->w74) {
            Obj_DisableChoiceById(self->wcc, c);
            if (chk4(r7)) {
                Obj_DisableChoiceById(self->wcc, c2);
            } else {
                Obj_EnableChoiceById(self->wcc, c2);
            }
            return;
        }
        if (chk4(r7)) {
            Obj_DisableChoiceById(self->wcc, c);
        } else {
            Obj_EnableChoiceById(self->wcc, c);
        }
        Obj_DisableChoiceById(self->wcc, c2);
        return;
    }
}

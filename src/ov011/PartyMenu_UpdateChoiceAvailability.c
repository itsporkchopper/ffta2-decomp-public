#include "party_menu.h"

extern s32 PartyMenu_GetEntryMode(void);
extern void *Obj_FindItemIndexById(s32, s32);
extern u32 Unit_GetProperty(u32, s32);
extern void Obj_DisableChoiceById(s32, void *);
extern void Obj_EnableChoiceById(s32, void *);

#pragma opt_lifetimes off
static inline BOOL chk(u32 unit, s32 propertyId, u32 propertyMask) {
    return (Unit_GetProperty(unit, propertyId) & propertyMask) != 0;
}

static inline BOOL chk4(u32 unit) {
    return Unit_GetProperty(unit, 4) != 0;
}

void PartyMenu_UpdateChoiceAvailability(PartyMenuContext *self) {
    u32 unit;
    void *b;
    void *c4;
    void *a;
    void *c3;
    void *c5;
    void *c;
    void *a2;
    void *c2;
    unit = *(u32 *)self->selectedEntry;
    if (self->menuObjectId == -1) return;
    switch (PartyMenu_GetEntryMode()) {
    case 0:
        c = Obj_FindItemIndexById(self->menuObjectId, 3);
        b = Obj_FindItemIndexById(self->menuObjectId, 5);
        c4 = Obj_FindItemIndexById(self->menuObjectId, 6);
        if (chk(unit, 8, 0x200)) {
            Obj_DisableChoiceById(self->menuObjectId, c);
            Obj_DisableChoiceById(self->menuObjectId, b);
            Obj_DisableChoiceById(self->menuObjectId, c4);
        } else {
            Obj_EnableChoiceById(self->menuObjectId, c);
            Obj_EnableChoiceById(self->menuObjectId, b);
            Obj_EnableChoiceById(self->menuObjectId, c4);
        }
        a = Obj_FindItemIndexById(self->menuObjectId, 8);
        if (chk4(unit)) {
            Obj_DisableChoiceById(self->menuObjectId, a);
        } else {
            Obj_EnableChoiceById(self->menuObjectId, a);
        }
        return;
    case 4:
        c3 = Obj_FindItemIndexById(self->menuObjectId, 3);
        c2 = Obj_FindItemIndexById(self->menuObjectId, 5);
        a2 = Obj_FindItemIndexById(self->menuObjectId, 6);
        if (chk(unit, 8, 0x200)) {
            Obj_DisableChoiceById(self->menuObjectId, c3);
            Obj_DisableChoiceById(self->menuObjectId, c2);
            Obj_DisableChoiceById(self->menuObjectId, a2);
        } else {
            Obj_EnableChoiceById(self->menuObjectId, c3);
            Obj_EnableChoiceById(self->menuObjectId, c2);
            Obj_EnableChoiceById(self->menuObjectId, a2);
        }
        return;
    case 1:
        c5 = Obj_FindItemIndexById(self->menuObjectId, 0xb);
        if (chk4(unit)) {
            Obj_DisableChoiceById(self->menuObjectId, c5);
        } else {
            Obj_EnableChoiceById(self->menuObjectId, c5);
        }
        return;
    case 2:
        c = Obj_FindItemIndexById(self->menuObjectId, 0xc);
        c2 = Obj_FindItemIndexById(self->menuObjectId, 0xb);
        if (self->selectedEntry == self->extraEntry) {
            Obj_DisableChoiceById(self->menuObjectId, c);
            if (chk4(unit)) {
                Obj_DisableChoiceById(self->menuObjectId, c2);
            } else {
                Obj_EnableChoiceById(self->menuObjectId, c2);
            }
            return;
        }
        if (chk4(unit)) {
            Obj_DisableChoiceById(self->menuObjectId, c);
        } else {
            Obj_EnableChoiceById(self->menuObjectId, c);
        }
        Obj_DisableChoiceById(self->menuObjectId, c2);
        return;
    }
}

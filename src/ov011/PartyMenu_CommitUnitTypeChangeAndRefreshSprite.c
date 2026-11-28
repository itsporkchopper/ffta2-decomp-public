#include "types.h"

typedef struct {
    u8 pad0[0x6c];
    void **p;
    u8 pad70[0x60d - 0x70];
    u8 b60d;
} Self;

extern s32 Unit_HasResettableType(void *);
extern void Unit_ResetTypeAndBaseProperties(void *);
extern void Unit_ChangeType(void *, s32);
extern void MenuUnitSprite_ReleaseEntryAnimation(void *);
extern void MenuUnitSprite_TransferStagedAnimation(void *);

s32 PartyMenu_CommitUnitTypeChangeAndRefreshSprite(Self *self) {
    if (Unit_HasResettableType(*self->p) != 0) {
        Unit_ResetTypeAndBaseProperties(*self->p);
    } else {
        Unit_ChangeType(*self->p, self->b60d);
    }
    MenuUnitSprite_ReleaseEntryAnimation(self->p);
    MenuUnitSprite_TransferStagedAnimation(self->p);
    return -1;
}

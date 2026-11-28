#include "types.h"

typedef struct {
    u8 pad0[0x6c];
    void **selectedUnitSpriteEntry;
    u8 pad70[0x60d - 0x70];
    u8 selectedUnitType;
} Self;

extern s32 Unit_HasResettableType(void *);
extern void Unit_ResetTypeAndBaseProperties(void *);
extern void Unit_ChangeType(void *, s32);
extern void MenuUnitSprite_ReleaseEntryAnimation(void *);
extern void MenuUnitSprite_TransferStagedAnimation(void *);

s32 PartyMenu_CommitUnitTypeChangeAndRefreshSprite(Self *self) {
    if (Unit_HasResettableType(*self->selectedUnitSpriteEntry) != 0) {
        Unit_ResetTypeAndBaseProperties(*self->selectedUnitSpriteEntry);
    } else {
        Unit_ChangeType(*self->selectedUnitSpriteEntry, self->selectedUnitType);
    }
    MenuUnitSprite_ReleaseEntryAnimation(self->selectedUnitSpriteEntry);
    MenuUnitSprite_TransferStagedAnimation(self->selectedUnitSpriteEntry);
    return -1;
}

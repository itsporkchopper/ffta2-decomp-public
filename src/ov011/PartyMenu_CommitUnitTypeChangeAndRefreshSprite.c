#include "party_menu.h"

extern s32 Unit_HasResettableType(void *);
extern void Unit_ResetTypeAndBaseProperties(void *);
extern void Unit_ChangeType(void *, s32);
extern void MenuUnitSprite_ReleaseEntryAnimation(void *);
extern void MenuUnitSprite_TransferStagedAnimation(void *);

s32 PartyMenu_CommitUnitTypeChangeAndRefreshSprite(PartyMenuContext *self) {
    if (Unit_HasResettableType(*(void **)self->selectedEntry) != 0) {
        Unit_ResetTypeAndBaseProperties(*(void **)self->selectedEntry);
    } else {
        Unit_ChangeType(*(void **)self->selectedEntry, self->requestedUnitType);
    }
    MenuUnitSprite_ReleaseEntryAnimation(self->selectedEntry);
    MenuUnitSprite_TransferStagedAnimation(self->selectedEntry);
    return -1;
}

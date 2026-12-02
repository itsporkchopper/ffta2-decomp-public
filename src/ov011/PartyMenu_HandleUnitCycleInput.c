#include "party_menu.h"

extern s32 HelpWindow_IsReady(void);
extern s32 HelpWindow_IsClosed(void);
extern s32 ItemInfo_IsDetailTransitioning(void);
extern BOOL PartyMenu_AdvanceUnitEntryIndex(PartyMenuContext *, s32);
extern BOOL PartyMenu_RetreatUnitEntryIndex(PartyMenuContext *, s32);
extern void PartyMenu_SelectUnitEntry(PartyMenuContext *, struct PartyMenuUnitEntry *);
extern void MenuUnitSprite_DisableAnimationTwentyFiveLooping(struct PartyMenuUnitEntry *);
extern s32 Obj_IsCurrentById(s32);
extern void Obj_ClearCurrentById(s32);
extern void Sound_PlayMenuEffect(s32);

s32 PartyMenu_HandleUnitCycleInput(PartyMenuContext *self, u32 keys, s32 flag) {
    s32 entryChanged = 0;
    s32 r5 = 0;
    if (HelpWindow_IsReady() == 0) {
        if (HelpWindow_IsClosed() == 0) {
            return 0xb;
        }
    }
    if (!self->flags.unitCycleEnabled) {
        return 0xb;
    }
    if (ItemInfo_IsDetailTransitioning() == 1) {
        return 0xb;
    }
    if (self->viewCode == 6 || self->viewCode == 5 || self->viewCode == 3 || self->viewCode == 0x14) {
        r5 = 1;
    }
    if (keys & 0x100) {
        entryChanged = PartyMenu_AdvanceUnitEntryIndex(self, r5);
    } else if (keys & 0x200) {
        entryChanged = PartyMenu_RetreatUnitEntryIndex(self, r5);
    }
    if (entryChanged != 0) {
        PartyMenu_SelectUnitEntry(self, self->entries[self->selectedEntryIndex]);
        if (flag != 0) {
            MenuUnitSprite_DisableAnimationTwentyFiveLooping(self->selectedEntry);
        }
        if (self->menuObjectId != -1) {
            if (Obj_IsCurrentById(self->menuObjectId) != 0) {
                Obj_ClearCurrentById(self->menuObjectId);
            }
        }
        Sound_PlayMenuEffect(8);
        return 0x11;
    }
    return 0xb;
}

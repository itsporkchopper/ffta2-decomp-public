#include "party_menu.h"

typedef struct {
    u32 unit;
    u8 pad4[0x6e - 4];
    u8 tileX;
    u8 tileY;
} PartyMenuUnitEntryView;

extern s32 PartyMenu_TryShowUnitMessageWindow(u32);
extern s32 Obj_GetSelectedItemById(s32);
extern void PartyMenu_ProcessHelpWindowRequest(PartyMenuContext *, s32, s32, s32, s32);
extern void MapCursor_SetTilePosition(s32, s32);

s32 PartyMenu_PollSelectedUnitWindowSetup(PartyMenuContext *self, s32 fallbackTaskState, u8 resumeTaskState, s32 refreshHelp) {
    if (PartyMenu_TryShowUnitMessageWindow(((PartyMenuUnitEntryView *)self->selectedEntry)->unit) != 0) {
        self->resumeTaskState = resumeTaskState;
        if (refreshHelp != 0) {
            PartyMenu_ProcessHelpWindowRequest(self, Obj_GetSelectedItemById(self->menuObjectId), 0, 0, 0);
        }
        MapCursor_SetTilePosition(((PartyMenuUnitEntryView *)self->selectedEntry)->tileX, ((PartyMenuUnitEntryView *)self->selectedEntry)->tileY);
        return 7;
    }
    return fallbackTaskState;
}

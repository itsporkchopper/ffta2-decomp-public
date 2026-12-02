#include "party_menu.h"

extern s32 PartyMenu_GetEntryMode(void);
extern void Mem_Free(void *);

void PartyMenu_FreeContext(void) {
    if (gPartyMenu == 0) return;
    if (PartyMenu_GetEntryMode() == 3 || PartyMenu_GetEntryMode() == 6) {
        Mem_Free(gPartyMenu->entryStorage);
        gPartyMenu->entryStorage = 0;
    }
    Mem_Free(gPartyMenu);
    gPartyMenu = 0;
}

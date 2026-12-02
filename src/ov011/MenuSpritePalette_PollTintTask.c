#include "party_menu.h"

extern s32 MenuSpritePalette_PollTint(void *);
extern void Task_Kill(void *);

void MenuSpritePalette_PollTintTask(void *task) {
    PartyMenuContext *context = gPartyMenu;
    if (MenuSpritePalette_PollTint(context->selectedEntry) == 0) return;
    Task_Kill(task);
    context->auxiliaryTask = 0;
}

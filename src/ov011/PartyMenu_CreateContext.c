#include "party_menu.h"

PartyMenuContext *gPartyMenu;

extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 Inventory_CountOwnedEquipmentEntries(void);
extern s32 Inventory_CountOwnedConsumableEntries(void);

PartyMenuContext *PartyMenu_CreateContext(u32 *task) {
    PartyMenuContext *context = Mem_AllocFromHeap(5, PARTY_MENU_CONTEXT_SIZE, 2, 1);
    MI_CpuFill8(context, 0, PARTY_MENU_CONTEXT_SIZE);
    context->menuObjectId = -1;
    context->storedMessageGroupIds[0] = 0xff;
    context->storedMessageGroupIds[1] = 0xff;
    context->shownHelpContentKey = 0xffff;
    context->requestedViewCode = 1;
    context->viewCode = 1;
    context->messageGroupHeapId = 5;
    context->task = task;
    context->sharedWindowTextAllocation = -1;
    if (Inventory_CountOwnedEquipmentEntries() + Inventory_CountOwnedConsumableEntries() == 0) {
        context->flagsWord |= PARTY_MENU_FLAG_INVENTORY_EMPTY;
    }
    gPartyMenu = context;
    return context;
}

#include "menu_graphics_unit_strip_storage.h"
#include "menu_graphics_unit_resource.h"
extern struct { u8 pad[0xc]; s32 sharedSubResourcesEnabled; u8 pad2[4]; s32 subDisplayState; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern MenuGraphicsUnitTransferSlot *MenuGraphics_FindUnitTransferSlot(void *unitKey);
extern void MenuGraphics_QueueUnitResourceTransfers(MenuGraphicsUnitTransferSlot *transferSlot);
void MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers(void) {
    u8 i;
    MenuGraphicsUnitTransferSlot *transferSlot;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.sharedSubResourcesEnabled == 0 || gMenuGraphicsUnitResourceState == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 6) return;
    gMenuGraphicsUnitResourceState->animationAdvanceEnabled = 0;
    i = 0;
    goto cond;
body:
    gMenuGraphicsUnitResourceState->animationSlots[i].animationStepCounter = 0;
    gMenuGraphicsUnitResourceState->animationSlots[i].animationStepIndex = 0;
    i++;
cond:
    if (i < MENU_GRAPHICS_UNIT_ANIMATION_SLOT_COUNT) goto body;
    transferSlot = MenuGraphics_FindUnitTransferSlot((void *)gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[0].unit);
    if (transferSlot != 0) MenuGraphics_QueueUnitResourceTransfers(transferSlot);
    transferSlot = MenuGraphics_FindUnitTransferSlot((void *)gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[MENU_GRAPHICS_UNIT_STRIP_CENTER_SLOT].unit);
    if (transferSlot != 0) MenuGraphics_QueueUnitResourceTransfers(transferSlot);
}

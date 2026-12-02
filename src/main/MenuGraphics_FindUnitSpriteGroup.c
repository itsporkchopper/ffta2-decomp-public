#include "menu_graphics_shared_sub_resources.h"
extern s32 MenuGraphics_FindUnitTransferSlotIndex(u32 k);
MenuGraphicsSpriteList *MenuGraphics_FindUnitSpriteGroup(void *unitKey)
{
    u32 *unitKeyAddress = unitKey;
    s32 i;
    if (unitKeyAddress == 0 || *unitKeyAddress == 0) return 0;
    i = MenuGraphics_FindUnitTransferSlotIndex(*unitKeyAddress);
    if (i == -1) return 0;
    return &gMenuGraphicsSharedSubObjResource5LoadPrefix.lists[i];
}

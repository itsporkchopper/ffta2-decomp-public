#ifndef FFTA2_ITEM_ICON_LOAD_SLOTS_H
#define FFTA2_ITEM_ICON_LOAD_SLOTS_H

#include "types.h"

/* Slots 0-2 hold the icon banks, slot 3 the palette, slot 4 the
 * single-texture read; flags bit 0 means the slot owns its data. */
typedef struct {
    void *fileHandle;
    u8 *bankHeader;
    u8 *data;
    u32 flags;
} ItemIconLoadSlot;

extern ItemIconLoadSlot gItemIconLoadSlots[5];
extern ItemIconLoadSlot gItemIconPaletteLoadSlot;
extern ItemIconLoadSlot gItemIconTextureReadSlot;

typedef char ItemIconLoadSlotSizeCheck[(sizeof(ItemIconLoadSlot) == 16) ? 1 : -1];

#endif

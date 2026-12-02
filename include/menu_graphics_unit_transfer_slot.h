#ifndef FFTA2_MENU_GRAPHICS_UNIT_TRANSFER_SLOT_H
#define FFTA2_MENU_GRAPHICS_UNIT_TRANSFER_SLOT_H

#include "assert_size.h"
#include "types.h"

#define MENU_GRAPHICS_UNIT_TRANSFER_SLOT_COUNT 9

typedef struct MenuGraphicsUnitTransferSlot {
    u8 reserved;
    u8 unk_01[3];
    void *unitKey;
    u32 imageTransferByteOffset;
    u32 paletteTransferByteOffset;
} MenuGraphicsUnitTransferSlot;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsUnitTransferSlot, 0x10);

#endif

#ifndef FFTA2_MENU_GRAPHICS_UNIT_RESOURCE_H
#define FFTA2_MENU_GRAPHICS_UNIT_RESOURCE_H

#include "file_entry_slot.h"
#include "menu_graphics_unit_transfer_slot.h"

enum {
    MENU_GRAPHICS_UNIT_RESOURCE_ENTRY_COUNT = 0x18,
    MENU_GRAPHICS_UNIT_RESOURCE_IMAGE_BYTES = 0x280,
    MENU_GRAPHICS_UNIT_RESOURCE_PALETTE_BYTES = 0x20,
    MENU_GRAPHICS_UNIT_ANIMATION_SLOT_COUNT = 3,
    MENU_GRAPHICS_UNIT_RETIRED_READ_COUNT = 0x18
};

typedef struct MenuGraphicsUnitResourceEntry {
    u8 imageData[MENU_GRAPHICS_UNIT_RESOURCE_IMAGE_BYTES];
    u8 sourcePalette[MENU_GRAPHICS_UNIT_RESOURCE_PALETTE_BYTES];
    u8 stagedPalette[MENU_GRAPHICS_UNIT_RESOURCE_PALETTE_BYTES];
    u8 effectPalette[MENU_GRAPHICS_UNIT_RESOURCE_PALETTE_BYTES];
    void *unitKey;
    FileEntrySlot *fileEntry;
    u32 readByteCount;
    u8 *readBuffer;
    u8 cachedPaletteEffectMode;
    u8 cachedPaletteIntensity;
    union {
        u8 packed;
        struct {
            u8 useAlternateImage : 1;
            u8 unk_2f2_1 : 1;
            u8 exitMarked : 1;
            u8 unk_2f2_3 : 5;
        } bits;
    } resourceFlags;
    u8 unk_2f3;
} MenuGraphicsUnitResourceEntry;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsUnitResourceEntry, 0x2f4);

typedef struct MenuGraphicsUnitResourceStatePrefix {
    MenuGraphicsUnitTransferSlot transferSlots[MENU_GRAPHICS_UNIT_TRANSFER_SLOT_COUNT];
    MenuGraphicsUnitResourceEntry unitResourceEntries[MENU_GRAPHICS_UNIT_RESOURCE_ENTRY_COUNT];
} MenuGraphicsUnitResourceStatePrefix;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsUnitResourceStatePrefix, 0x4770);

typedef struct MenuGraphicsUnitAnimationSlot {
    u32 resourceLoadState;
    void *unitKey;
    u8 alternateImageFrames[2 * MENU_GRAPHICS_UNIT_RESOURCE_IMAGE_BYTES];
    FileEntrySlot *fileEntry;
    u32 readByteCount;
    u8 *readBuffer;
    u32 animationStepCounter;
    u8 animationStepIndex;
    u8 cachedAnimationStepIndex;
    u8 unk_51a[2];
    u32 lastUseCounter; /* Assigned when the slot is allocated. */
} MenuGraphicsUnitAnimationSlot;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsUnitAnimationSlot, 0x520);

typedef struct MenuGraphicsRetiredResourceRead {
    FileEntrySlot *fileEntry;
    u8 *readBuffer;
} MenuGraphicsRetiredResourceRead;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsRetiredResourceRead, 8);

typedef struct MenuGraphicsUnitResourceState {
    MenuGraphicsUnitResourceStatePrefix resources;
    u8 animationSlotIndex;
    u8 unk_4771[3];
    u32 animationUseCounter;
    MenuGraphicsUnitAnimationSlot animationSlots[MENU_GRAPHICS_UNIT_ANIMATION_SLOT_COUNT];
    u32 animationAdvanceEnabled;
    MenuGraphicsRetiredResourceRead retiredReads[MENU_GRAPHICS_UNIT_RETIRED_READ_COUNT];
} MenuGraphicsUnitResourceState;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsUnitResourceState, 0x579c);

extern MenuGraphicsUnitResourceState *gMenuGraphicsUnitResourceState;

#endif

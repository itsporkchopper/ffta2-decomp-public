#include "types.h"

// linker-alias: gItemInfoHighlightedEquipmentSlotUnreferencedStorage gItemInfoHighlightedEquipmentSlot 0x1 .data

typedef struct {
    u8 equipmentSlot;
    u8 reserved[3];
} ItemInfoHighlightedEquipmentSlot;

ItemInfoHighlightedEquipmentSlot gItemInfoHighlightedEquipmentSlot = { 255, { 0, 0, 0 } };

#include "types.h"

// linker-alias: gMenuGraphicsUnitPreviewScrollOffsetTable gMenuGraphicsItemPropertyIconPriorities 0x4 .rodata

typedef struct {
    u8 itemPropertyIconPriorities[4];
    s8 unitPreviewScrollOffsets[11];
    u8 reserved;
} MenuGraphicsItemIconAndPreviewScrollData;

const MenuGraphicsItemIconAndPreviewScrollData gMenuGraphicsItemPropertyIconPriorities = {
    { 4, 3, 2, 0 },
    { 0, -1, -2, -1, 1, 1, -1, 1, -1, 1, 0 },
    0,
};

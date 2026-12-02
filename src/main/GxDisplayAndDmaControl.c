#include "types.h"

// linker-alias: GXi_DmaId gGxDisplayState 0x4 .data

typedef struct {
    u16 displayEnabled;
    u16 reserved;
    s32 dmaChannel;
} GxDisplayAndDmaControl;

GxDisplayAndDmaControl gGxDisplayState = { 1, 0, 3 };

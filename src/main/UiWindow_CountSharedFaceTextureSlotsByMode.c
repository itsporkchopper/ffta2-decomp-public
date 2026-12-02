#include "types.h"

typedef struct {
    u32 faceTextureHandle;
    u8 b4;
    u8 pad5[3];
    s32 pending : 1;
    s32 rest : 31;
} UnitFaceTextureSlot;

typedef struct {
    u8 pad[0x7c];
    UnitFaceTextureSlot slots[2];
} UnitFaceTextureSlotTable;

typedef struct {
    u8 pad[0x24];
    UnitFaceTextureSlotTable *faceTextureSlotTable;
} UiWindowsFaceTextureView;

extern UiWindowsFaceTextureView gUiWindows;

#pragma opt_strength_reduction off
u32 UiWindow_CountSharedFaceTextureSlotsByMode(u32 mode)
{
    s32 i;
    u8 matchingSlotCount = 0;
    UnitFaceTextureSlot *slot;

    if (gUiWindows.faceTextureSlotTable == 0) {
        return 0;
    }
    i = 0;
    goto c;
b:
    slot = &gUiWindows.faceTextureSlotTable->slots[i];
    switch (mode) {
    case 0:
        if (slot->faceTextureHandle == 0) {
            matchingSlotCount++;
        }
        break;
    case 1:
        if (slot->pending != 0) {
            matchingSlotCount++;
        }
        break;
    case 2:
        if (slot->faceTextureHandle != 0) {
            if (slot->pending == 0) {
                matchingSlotCount++;
            }
        }
        break;
    }
    i++;
c:
    if (i < 2) goto b;
    return matchingSlotCount;
}

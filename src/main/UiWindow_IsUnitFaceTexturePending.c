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
s32 UiWindow_IsUnitFaceTexturePending(u32 faceTextureHandle)
{
    s32 i;
    UnitFaceTextureSlot *slot;

    if (gUiWindows.faceTextureSlotTable == 0) {
        return 0;
    }
    if (faceTextureHandle == 0) {
        return 0;
    }
    i = 0;
    goto c;
b:
    slot = &gUiWindows.faceTextureSlotTable->slots[i];
    if (faceTextureHandle == slot->faceTextureHandle) {
        return slot->pending;
    }
    i++;
c:
    if (i < 2) goto b;
    return 0;
}

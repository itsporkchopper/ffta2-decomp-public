#include "ui_texture_cache.h"
#include "types.h"

typedef struct {
    u32 faceTextureHandle;
    u8 refCount;
    u8 pad5[3];
    u32 pending : 1;
    u32 rest : 31;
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

extern u32 UiTexture_FindFaceForUnit(u32 unitAddress);
extern u32 Unit_GetFaceTextureId(u32 unitAddress);

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
u32 UiWindow_AcquireUnitFaceTexture(u32 unitAddress, u32 *requestSucceededOut)
{
    u32 faceTextureHandle;
    s32 i;
    UnitFaceTextureSlot *slot;

    if (requestSucceededOut != 0) {
        *requestSucceededOut = 1;
    }
    if (gUiWindows.faceTextureSlotTable == 0) {
        return 0;
    }
    faceTextureHandle = UiTexture_FindFaceForUnit(unitAddress);
    if (faceTextureHandle != 0) {
        i = 0;
        goto c1;
    b1:
        slot = &gUiWindows.faceTextureSlotTable->slots[i];
        if (faceTextureHandle == slot->faceTextureHandle) {
            slot->refCount++;
            return faceTextureHandle;
        }
        i++;
    c1:
        if (i < 2) goto b1;
    }
    i = 0;
    goto c2;
b2:
    slot = &gUiWindows.faceTextureSlotTable->slots[i];
    if (slot->faceTextureHandle == 0) goto d2;
    i++;
c2:
    if (i < 2) goto b2;
d2:
    if (i == 2) {
        return 0;
    }
    slot->faceTextureHandle = (u32)UiTexture_RequestFaceById(Unit_GetFaceTextureId(unitAddress), 1);
    slot->refCount = 0;
    slot->pending = 0;
    if (slot->faceTextureHandle == 0) {
        if (requestSucceededOut != 0) {
            *requestSucceededOut = 0;
        }
    } else {
        slot->refCount = 1;
        slot->pending = 1;
    }
    return slot->faceTextureHandle;
}

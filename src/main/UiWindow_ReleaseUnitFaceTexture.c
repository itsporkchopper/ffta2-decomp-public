#include "types.h"

typedef struct {
    u32 faceTextureHandle;
    u8 refCount;
    u8 pad5[3];
    s32 flag : 1;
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
extern void UiWindow_ReleaseUnusedFaceTexture(UnitFaceTextureSlot *faceTextureSlot);

#pragma opt_strength_reduction off
void UiWindow_ReleaseUnitFaceTexture(u32 faceTextureHandle)
{
    s32 i;
    UnitFaceTextureSlot *slot;

    if (gUiWindows.faceTextureSlotTable == 0) {
        return;
    }
    i = 0;
    goto c;
b:
    slot = &gUiWindows.faceTextureSlotTable->slots[i];
    if (faceTextureHandle == slot->faceTextureHandle) goto d;
    i++;
c:
    if (i < 2) goto b;
d:
    slot->refCount = slot->refCount - 1;
    UiWindow_ReleaseUnusedFaceTexture(slot);
}

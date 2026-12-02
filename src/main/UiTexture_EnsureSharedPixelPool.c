#include "types.h"
extern struct { s32 poolAddress; s32 f4; s32 f8; s32 slotCount; } gUiTextureSharedPixelPoolOffset;
extern s32 Scene_GetCurrentId(void);
extern s32 Heap_AllocById(s32 heapIndex, s32 sizeBytes);
void UiTexture_EnsureSharedPixelPool(void)
{
    s32 slotCount;
    s32 poolAddress;
    if (Scene_GetCurrentId() == 2) slotCount = 2; else slotCount = 1;
    if (gUiTextureSharedPixelPoolOffset.poolAddress != -1) return;
    poolAddress = Heap_AllocById(1, slotCount * 9 * 0x400);
    gUiTextureSharedPixelPoolOffset.poolAddress = poolAddress;
    gUiTextureSharedPixelPoolOffset.f4 = -1;
    gUiTextureSharedPixelPoolOffset.f8 = -1;
    gUiTextureSharedPixelPoolOffset.slotCount = slotCount;
}

#include "types.h"
typedef struct { s32 poolAddress; } UiTextureSharedPixelPoolView;
extern UiTextureSharedPixelPoolView gUiTextureSharedPixelPoolOffset;
extern u32 Heap_FreeById(s32 heapIndex, UiTextureSharedPixelPoolView *address);
void UiTexture_ReleaseSharedPixelPool(void)
{
    UiTextureSharedPixelPoolView *sharedPixelPool = &gUiTextureSharedPixelPoolOffset;
    s32 poolAddress = sharedPixelPool->poolAddress;
    if (poolAddress == -1) return;
    Heap_FreeById(1, sharedPixelPool);
    gUiTextureSharedPixelPoolOffset.poolAddress = -1;
}

#include "types.h"
extern struct { s32 f0; s32 f4; s32 f8; s32 fc; } gUiTextureSharedPixelPoolOffset;
extern s32 Scene_GetCurrentId(void);
extern s32 Heap_AllocById(s32 a, s32 b);
void UiTexture_EnsureSharedPixelPool(void)
{
    s32 n;
    s32 r;
    if (Scene_GetCurrentId() == 2) n = 2; else n = 1;
    if (gUiTextureSharedPixelPoolOffset.f0 != -1) return;
    r = Heap_AllocById(1, n * 9 * 0x400);
    gUiTextureSharedPixelPoolOffset.f0 = r;
    gUiTextureSharedPixelPoolOffset.f4 = -1;
    gUiTextureSharedPixelPoolOffset.f8 = -1;
    gUiTextureSharedPixelPoolOffset.fc = n;
}

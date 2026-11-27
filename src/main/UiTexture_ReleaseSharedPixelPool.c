#include "types.h"
typedef struct { s32 f0; } G;
extern G gUiTextureSharedPixelPoolOffset;
extern u32 Heap_FreeById(s32 a, G *p);
void UiTexture_ReleaseSharedPixelPool(void)
{
    G *g = &gUiTextureSharedPixelPoolOffset;
    s32 t = g->f0;
    if (t == -1) return;
    Heap_FreeById(1, g);
    gUiTextureSharedPixelPoolOffset.f0 = -1;
}

#include "types.h"
typedef struct { s32 f0; } G;
extern G data_0212f31c;
extern u32 Heap_FreeById(s32 a, G *p);
void UiTexture_ReleaseSharedPixelPool(void)
{
    G *g = &data_0212f31c;
    s32 t = g->f0;
    if (t == -1) return;
    Heap_FreeById(1, g);
    data_0212f31c.f0 = -1;
}

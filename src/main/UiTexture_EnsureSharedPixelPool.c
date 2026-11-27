#include "types.h"
extern struct { s32 f0; s32 f4; s32 f8; s32 fc; } data_0212f31c;
extern s32 Scene_GetCurrentId(void);
extern s32 Heap_AllocById(s32 a, s32 b);
void UiTexture_EnsureSharedPixelPool(void)
{
    s32 n;
    s32 r;
    if (Scene_GetCurrentId() == 2) n = 2; else n = 1;
    if (data_0212f31c.f0 != -1) return;
    r = Heap_AllocById(1, n * 9 * 0x400);
    data_0212f31c.f0 = r;
    data_0212f31c.f4 = -1;
    data_0212f31c.f8 = -1;
    data_0212f31c.fc = n;
}

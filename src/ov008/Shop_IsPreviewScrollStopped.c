#include "types.h"

typedef struct {
    u8 pad[0x4a];
    s16 f4a;
} S;

extern S gShopRecipePreviewSelection;

u32 Shop_IsPreviewScrollStopped(void)
{
    return gShopRecipePreviewSelection.f4a == 0;
}

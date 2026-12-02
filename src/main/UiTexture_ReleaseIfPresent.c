#include "types.h"
extern void UiTexture_Release(u32 a);
void UiTexture_ReleaseIfPresent(u32 texture)
{
    if (texture == 0) return;
    UiTexture_Release(texture);
}

#include "types.h"
extern void UiTexture_Release(u32 a);
void UiTexture_ReleaseIfPresent(u32 a)
{
    if (a == 0) return;
    UiTexture_Release(a);
}

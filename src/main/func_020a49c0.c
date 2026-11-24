#include "types.h"
extern void UiTexture_Release(u32 a);
void func_020a49c0(u32 a)
{
    if (a == 0) return;
    UiTexture_Release(a);
}

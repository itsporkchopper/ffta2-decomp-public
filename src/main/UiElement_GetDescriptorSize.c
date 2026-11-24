#include "types.h"

s32 UiElement_GetDescriptorSize(u32 v)
{
    switch (v) {
    case 1:
        return 0x14;
    case 3:
        return 0x10;
    case 2:
        return 0x18;
    case 4:
        return 0x18;
    default:
        return 0;
    }
}

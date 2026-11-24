#include "types.h"

s32 UiElement_GetRuntimeSize(u32 kind)
{
    switch (kind) {
    case 1:
        return 0x20;
    case 3:
        return 0x28;
    case 2:
        return 0x24;
    case 4:
        return 0x18;
    default:
        return 0;
    }
}

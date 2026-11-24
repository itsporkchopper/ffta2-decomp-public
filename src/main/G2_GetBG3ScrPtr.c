#include "types.h"

void *G2_GetBG3ScrPtr(void)
{
    u32 bgMode = *(vu32 *)0x4000000 & 7;
    u32 bgControl = *(vu16 *)0x400000e;
    u32 screenOffset = ((*(vu32 *)0x4000000 & 0x38000000) >> 27) << 16;
    u32 screenBlock = (bgControl & 0x1f00) >> 8;

    switch (bgMode) {
    case 0:
    case 1:
    case 2:
        return (void *)(0x6000000 + screenOffset + (screenBlock << 11));
    case 3:
    case 4:
    case 5:
        if (bgControl & 0x80) {
            return (void *)(0x6000000 + (screenBlock << 14));
        }
        return (void *)(0x6000000 + screenOffset + (screenBlock << 11));
    case 6:
        return 0;
    default:
        return 0;
    }
}

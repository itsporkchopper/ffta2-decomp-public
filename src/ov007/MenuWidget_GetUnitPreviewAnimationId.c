#include "types.h"

u32 MenuWidget_GetUnitPreviewAnimationId(u32 a)
{
    switch (a) {
    case 0:
        return 0x19;
    case 1:
        return 1;
    default:
        return 4;
    }
}

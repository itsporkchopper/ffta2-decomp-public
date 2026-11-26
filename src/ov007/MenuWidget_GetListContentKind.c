#include "types.h"

u32 MenuWidget_GetListContentKind(u32 a)
{
    switch (a) {
    case 0:
        return 1;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 8:
    case 9:
        return 0;
    case 7:
        return 2;
    default:
        return 4;
    }
}

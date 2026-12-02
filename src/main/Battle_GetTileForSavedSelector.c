#include "types.h"
s32 Battle_GetTileForSavedSelector(s32 selector, u8 *tileXOut, u8 *tileYOut)
{
    switch (selector) {
    case 1:
        *tileXOut = 3;
        *tileYOut = 1;
        return 1;
    case 2:
        *tileXOut = 10;
        *tileYOut = 3;
        return 1;
    case 3:
        *tileXOut = 8;
        *tileYOut = 14;
        return 1;
    case 4:
        *tileXOut = 2;
        *tileYOut = 12;
        return 1;
    }
    return 0;
}

#include "types.h"
s32 Battle_GetTileForSavedSelector(s32 v, u8 *a, u8 *b)
{
    switch (v) {
    case 1:
        *a = 3;
        *b = 1;
        return 1;
    case 2:
        *a = 10;
        *b = 3;
        return 1;
    case 3:
        *a = 8;
        *b = 14;
        return 1;
    case 4:
        *a = 2;
        *b = 12;
        return 1;
    }
    return 0;
}

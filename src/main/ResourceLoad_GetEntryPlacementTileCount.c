#include "types.h"

extern u8 *ResourceLoad_GetEntryDataHeader(void);

s32 ResourceLoad_GetEntryPlacementTileCount(void)
{
    u8 *r = ResourceLoad_GetEntryDataHeader();

    if (r == 0) return 0;
    if (r[4] == 0xff) return 0;
    if (r[6] == 0xff) return 1;
    if (r[8] == 0xff) return 2;
    if (r[10] == 0xff) return 3;
    if (r[12] == 0xff) return 4;
    if (r[14] == 0xff) return 5;
    if (r[16] == 0xff) return 6;
    if (r[18] == 0xff) return 7;
    if (r[20] == 0xff) return 8;
    if (r[22] == 0xff) return 9;
    if (r[24] == 0xff) return 10;
    if (r[26] == 0xff) return 11;
    return 12;
}

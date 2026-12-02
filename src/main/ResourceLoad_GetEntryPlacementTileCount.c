#include "types.h"

extern u8 *ResourceLoad_GetEntryDataHeader(void);

s32 ResourceLoad_GetEntryPlacementTileCount(void)
{
    u8 *entryDataHeader = ResourceLoad_GetEntryDataHeader();

    if (entryDataHeader == 0) return 0;
    if (entryDataHeader[4] == 0xff) return 0;
    if (entryDataHeader[6] == 0xff) return 1;
    if (entryDataHeader[8] == 0xff) return 2;
    if (entryDataHeader[10] == 0xff) return 3;
    if (entryDataHeader[12] == 0xff) return 4;
    if (entryDataHeader[14] == 0xff) return 5;
    if (entryDataHeader[16] == 0xff) return 6;
    if (entryDataHeader[18] == 0xff) return 7;
    if (entryDataHeader[20] == 0xff) return 8;
    if (entryDataHeader[22] == 0xff) return 9;
    if (entryDataHeader[24] == 0xff) return 10;
    if (entryDataHeader[26] == 0xff) return 11;
    return 12;
}

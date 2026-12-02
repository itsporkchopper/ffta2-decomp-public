#include "types.h"

extern u8 *ResourceLoad_GetEntryDataHeader(void);

void ResourceLoad_GetEntryPlacementTile(u32 placementIndex, u8 *a, u8 *b)
{
    u8 *entryDataHeader = ResourceLoad_GetEntryDataHeader();

    if (entryDataHeader == 0) return;
    if (a == 0 || b == 0) return;
    switch (placementIndex) {
    case 0:
        *a = entryDataHeader[4];
        *b = entryDataHeader[5];
        return;
    case 1:
        *a = entryDataHeader[6];
        *b = entryDataHeader[7];
        return;
    case 2:
        *a = entryDataHeader[8];
        *b = entryDataHeader[9];
        return;
    case 3:
        *a = entryDataHeader[10];
        *b = entryDataHeader[11];
        return;
    case 4:
        *a = entryDataHeader[12];
        *b = entryDataHeader[13];
        return;
    case 5:
        *a = entryDataHeader[14];
        *b = entryDataHeader[15];
        return;
    case 6:
        *a = entryDataHeader[16];
        *b = entryDataHeader[17];
        return;
    case 7:
        *a = entryDataHeader[18];
        *b = entryDataHeader[19];
        return;
    case 8:
        *a = entryDataHeader[20];
        *b = entryDataHeader[21];
        return;
    case 9:
        *a = entryDataHeader[22];
        *b = entryDataHeader[23];
        return;
    case 10:
        *a = entryDataHeader[24];
        *b = entryDataHeader[25];
        return;
    case 11:
        *a = entryDataHeader[26];
        *b = entryDataHeader[27];
        return;
    }
}

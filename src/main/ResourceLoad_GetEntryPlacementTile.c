#include "types.h"

extern u8 *ResourceLoad_GetEntryDataHeader(void);

void ResourceLoad_GetEntryPlacementTile(u32 c, u8 *a, u8 *b)
{
    u8 *r = ResourceLoad_GetEntryDataHeader();

    if (r == 0) return;
    if (a == 0 || b == 0) return;
    switch (c) {
    case 0:
        *a = r[4];
        *b = r[5];
        return;
    case 1:
        *a = r[6];
        *b = r[7];
        return;
    case 2:
        *a = r[8];
        *b = r[9];
        return;
    case 3:
        *a = r[10];
        *b = r[11];
        return;
    case 4:
        *a = r[12];
        *b = r[13];
        return;
    case 5:
        *a = r[14];
        *b = r[15];
        return;
    case 6:
        *a = r[16];
        *b = r[17];
        return;
    case 7:
        *a = r[18];
        *b = r[19];
        return;
    case 8:
        *a = r[20];
        *b = r[21];
        return;
    case 9:
        *a = r[22];
        *b = r[23];
        return;
    case 10:
        *a = r[24];
        *b = r[25];
        return;
    case 11:
        *a = r[26];
        *b = r[27];
        return;
    }
}

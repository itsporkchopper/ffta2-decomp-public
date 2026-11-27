#include "types.h"

extern u8 *ResourceLoad_GetEntryDataHeader(void);

u32 EventScript_GetEntryDataHeaderValue(u32 c)
{
    u8 *r = ResourceLoad_GetEntryDataHeader();

    if (r == 0) {
        return 0;
    }
    switch (c) {
    case 0:
        return r[2];
    case 1:
        return r[3];
    case 2:
        return r[1];
    case 3:
        return r[0];
    case 4:
        return r[0x1c] | ((u32)r[0x1d] << 24 >> 16);
    case 5:
        return r[0x1e] | ((u32)r[0x1f] << 24 >> 16);
    case 6:
        return r[0x20] | ((u32)r[0x21] << 24 >> 16);
    case 7:
        return r[0x22] | ((u32)r[0x23] << 24 >> 16);
    }
    return 0;
}

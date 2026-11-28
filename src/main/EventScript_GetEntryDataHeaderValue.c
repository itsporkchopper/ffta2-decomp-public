#include "types.h"

extern u8 *ResourceLoad_GetEntryDataHeader(void);

u32 EventScript_GetEntryDataHeaderValue(u32 headerValueSelector)
{
    u8 *entryDataHeader = ResourceLoad_GetEntryDataHeader();

    if (entryDataHeader == 0) {
        return 0;
    }
    switch (headerValueSelector) {
    case 0:
        return entryDataHeader[2];
    case 1:
        return entryDataHeader[3];
    case 2:
        return entryDataHeader[1];
    case 3:
        return entryDataHeader[0];
    case 4:
        return entryDataHeader[0x1c] | ((u32)entryDataHeader[0x1d] << 24 >> 16);
    case 5:
        return entryDataHeader[0x1e] | ((u32)entryDataHeader[0x1f] << 24 >> 16);
    case 6:
        return entryDataHeader[0x20] | ((u32)entryDataHeader[0x21] << 24 >> 16);
    case 7:
        return entryDataHeader[0x22] | ((u32)entryDataHeader[0x23] << 24 >> 16);
    }
    return 0;
}

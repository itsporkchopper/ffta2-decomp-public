#include "types.h"

extern u32 gResourceLoadEntryDataPayloads[];

u32 ResourceLoad_GetEntryDataHeader(void)
{
    return gResourceLoadEntryDataPayloads[0];
}

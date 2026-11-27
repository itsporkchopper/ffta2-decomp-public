#include "types.h"

extern u32 gResourceLoadEntryDataPayloads[];

u32 ResourceLoad_GetEntryTemplateData(void)
{
    return gResourceLoadEntryDataPayloads[1];
}

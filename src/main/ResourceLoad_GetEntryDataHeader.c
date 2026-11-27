#include "types.h"

extern u32 data_02131448[];

u32 ResourceLoad_GetEntryDataHeader(void)
{
    return data_02131448[0];
}

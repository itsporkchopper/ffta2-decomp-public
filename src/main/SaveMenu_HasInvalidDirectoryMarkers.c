#include "types.h"
#pragma opt_strength_reduction off

typedef struct { u32 w[11]; } E;

s32 SaveMenu_HasInvalidDirectoryMarkers(E *directoryBlocks)
{
    s32 i = 0;
    s32 j;
    goto co;
bo:
    j = 0;
    goto ci;
bi:
    if (directoryBlocks[j + 1].w[0] != 0x12345678) return 1;
    j++;
ci:
    if (j < 4) goto bi;
    i++;
    directoryBlocks = (E *)((u8 *)directoryBlocks + 0xdc);
co:
    if (i < 2) goto bo;
    return 0;
}

#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

typedef struct { u32 w[11]; } E;

extern void MI_CpuFill8(void *p, s32 a, s32 n);
extern s32 SaveMenu_CalculateBlockChecksum(void *data, s32 n);

void SaveMenu_InitializeEmptyDirectoryBlocks(u8 *directoryBlocks)
{
    s32 k;
    s32 i;
    s32 z;
    s32 j;
    u8 *directoryBlocksBase;
    directoryBlocksBase = directoryBlocks;
    MI_CpuFill8(directoryBlocks, 0, 0x1b8);
    i = z = 0;
    goto co;
bo:
    j = z;
    goto ci;
bi:
    ((E *)directoryBlocks)[j + 1].w[0] = 0x12345678;
    j++;
ci:
    if (j < 4) goto bi;
    i++;
    directoryBlocks += 0xdc;
co:
    if (i < 2) goto bo;
    i = 0;
    directoryBlocks = directoryBlocksBase;
    k = z;
    goto co2;
b2:
    *(u32 *)directoryBlocks = k;
    *(s32 *)directoryBlocks = SaveMenu_CalculateBlockChecksum(directoryBlocks, 0xdc);
    directoryBlocks += 0xdc;
    i++;
co2:
    if (i < 2) goto b2;
}

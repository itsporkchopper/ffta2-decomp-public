#include "types.h"

extern u32 gFsInitialized;
extern void FSi_InitRom(u32);

void FS_Init(u32 defaultDmaNo)
{
    if (gFsInitialized == 0) {
        gFsInitialized = 1;
        FSi_InitRom(defaultDmaNo);
    }
}

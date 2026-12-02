#ifndef FFTA2_EFX_RESOURCE_RELOCATION_SCRATCH_H
#define FFTA2_EFX_RESOURCE_RELOCATION_SCRATCH_H

#include "types.h"

typedef struct {
    u32 relocationBase;
    u8 trailingUnreferencedStorage[0x14];
} EfxRelocationScratch;

typedef char EfxRelocationScratchSizeCheck[(sizeof(EfxRelocationScratch) == 0x18) ? 1 : -1];

extern EfxRelocationScratch gEfxResourceRelocationBaseScratch;

#endif

#ifndef EFX_COMMON_H
#define EFX_COMMON_H

#include "types.h"

u32 EfxCommon_CreateInstance(u8 primaryAttachmentSlotCode, void *initialData,
    u32 initialDataByteCount, u32 sequenceResourceIndex);

#endif

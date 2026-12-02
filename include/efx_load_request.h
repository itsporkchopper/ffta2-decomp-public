#ifndef EFX_LOAD_REQUEST_H
#define EFX_LOAD_REQUEST_H

#include "assert_size.h"
#include "file_entry_slot.h"

typedef struct {
    u32 inUse;
    u32 sizeBytes;
    u8 *buffer;
    FileEntrySlot *fileEntry;
} EfxLoadRequest;
SYSTEM_DATA_ASSERT_SIZE(EfxLoadRequest, 0x10);

extern EfxLoadRequest gEfxFirstLoadRequestInUse[8];
u8 *Efx_GetLoadBuffer(u32 requestIndex);
void Efx_ResetLoadRequest(u32 requestIndex);
void EfxLoadRequest_Reset(EfxLoadRequest *request);

#endif

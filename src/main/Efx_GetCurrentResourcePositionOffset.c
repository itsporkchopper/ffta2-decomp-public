#include "types.h"

typedef struct EfxResourceOffsetReadHandleBits {
    u32 slotIndex : 6;
    u32 mid : 22;
    u32 f : 4;
} EfxResourceOffsetReadHandleBits;

typedef struct EfxResourceOffsetReadInstanceAccessView {
    u8 pad[0x21e];
    s16 resourceOffsetWorldX;
    s16 resourceOffsetWorldHeight;
    s16 resourceOffsetWorldZ;
    u8 pad224[4];
    u32 w228;
} EfxResourceOffsetReadInstanceAccessView;

typedef struct EfxResourceOffsetReadPoolEntryView {
    u32 handle;
    u32 w4;
    EfxResourceOffsetReadInstanceAccessView *instance;
    u32 pad[7];
} EfxResourceOffsetReadPoolEntryView;

typedef struct {
    EfxResourceOffsetReadPoolEntryView entries[16];
} EfxResourceOffsetReadPoolEntriesView;

extern EfxResourceOffsetReadPoolEntriesView gEfxPoolEntryAndLoadStatePrefix;
extern struct {
    u8 pad[0x14];
    u32 currentResourceHandle;
} gEfxPoolSharedMagicResourceHandle;
extern struct {
    u8 pad[0x80];
    u32 currentResourceKind;
} gEfxPoolResourceHeapOverrideIds;

static inline EfxResourceOffsetReadPoolEntryView *find(u32 handle)
{
    EfxResourceOffsetReadPoolEntryView *entry;
    EfxResourceOffsetReadHandleBits *handleBits = (EfxResourceOffsetReadHandleBits *)&handle;
    if (handleBits->slotIndex >= 16) {
        entry = 0;
    } else {
        entry = &gEfxPoolEntryAndLoadStatePrefix.entries[handleBits->slotIndex];
        if (entry->handle != handle) {
            entry = 0;
        }
    }
    return entry;
}

void Efx_GetCurrentResourcePositionOffset(s16 *worldOffsetXOut, s16 *worldOffsetHeightOut, s16 *worldOffsetZOut)
{
    EfxResourceOffsetReadPoolEntryView *entry;

    if (gEfxPoolResourceHeapOverrideIds.currentResourceKind != 1 && gEfxPoolResourceHeapOverrideIds.currentResourceKind != 3) {
        return;
    }
    entry = find(gEfxPoolSharedMagicResourceHandle.currentResourceHandle);
    if (worldOffsetXOut != 0) {
        *worldOffsetXOut = entry->instance->resourceOffsetWorldX;
    }
    if (worldOffsetHeightOut != 0) {
        *worldOffsetHeightOut = entry->instance->resourceOffsetWorldHeight;
    }
    if (worldOffsetZOut != 0) {
        *worldOffsetZOut = entry->instance->resourceOffsetWorldZ;
    }
}

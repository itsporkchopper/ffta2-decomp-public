#include "types.h"

typedef struct EfxResourceOffsetHandleBits {
    u32 slotIndex : 6;
    u32 mid : 22;
    u32 f : 4;
} EfxResourceOffsetHandleBits;

typedef struct EfxResourceOffsetInstanceAccessView {
    u8 pad[0x21e];
    s16 resourceOffsetWorldX;
    s16 resourceOffsetWorldHeight;
    s16 resourceOffsetWorldZ;
    u8 pad224[4];
    u32 w228;
} EfxResourceOffsetInstanceAccessView;

typedef struct EfxResourceOffsetPoolEntryView {
    u32 handle;
    u32 w4;
    EfxResourceOffsetInstanceAccessView *instance;
    u32 pad[7];
} EfxResourceOffsetPoolEntryView;

typedef struct {
    EfxResourceOffsetPoolEntryView entries[16];
} EfxResourceOffsetPoolEntriesView;

extern EfxResourceOffsetPoolEntriesView gEfxPoolEntryAndLoadStatePrefix;
extern struct {
    u8 pad[0x14];
    u32 currentResourceHandle;
} gEfxPoolSharedMagicResourceHandle;
extern struct {
    u8 pad[0x80];
    u32 currentResourceKind;
} gEfxPoolResourceHeapOverrideIds;

static inline EfxResourceOffsetPoolEntryView *find(u32 handle)
{
    EfxResourceOffsetPoolEntryView *entry;
    EfxResourceOffsetHandleBits *handleBits = (EfxResourceOffsetHandleBits *)&handle;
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

void Efx_SetCurrentResourcePositionOffset(s16 worldOffsetX, s16 worldOffsetHeight, s16 worldOffsetZ)
{
    EfxResourceOffsetPoolEntryView *entry;
    u32 currentResourceHandle = gEfxPoolSharedMagicResourceHandle.currentResourceHandle;

    if (currentResourceHandle == 0) {
        return;
    }
    if (gEfxPoolResourceHeapOverrideIds.currentResourceKind != 1 && gEfxPoolResourceHeapOverrideIds.currentResourceKind != 3) {
        return;
    }
    entry = find(currentResourceHandle);
    entry->instance->w228 |= 8;
    entry->instance->resourceOffsetWorldX = worldOffsetX;
    entry->instance->resourceOffsetWorldHeight = worldOffsetHeight;
    entry->instance->resourceOffsetWorldZ = worldOffsetZ;
}

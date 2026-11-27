#include "types.h"

typedef struct EfxPoolStatusHandleBits {
    u32 slotIndex : 6;
    u32 handleGeneration : 22;
    u32 handleType : 4;
} EfxPoolStatusHandleBits;

typedef struct EfxPoolStatusInstanceView {
    u8 pad[0x1ed];
    u8 playbackState;
    u8 pad2[0x1f2 - 0x1ee];
    u16 h1f2;
} EfxPoolStatusInstanceView;

typedef struct EfxPoolStatusEntryView {
    u32 handle;
    u32 resourceGroupAddress;
    EfxPoolStatusInstanceView *instance;
    u32 pad[2];
    u16 resourceId;
    u8 entryState : 4;
    u8 b16h : 4;
    u8 b17;
    struct EfxPoolStatusEntryView *next;
    struct EfxPoolStatusEntryView *prev;
    u32 pad2[2];
} EfxPoolStatusEntryView;

typedef struct {
    EfxPoolStatusEntryView entries[16];
} EfxPoolStatusTableView;

extern EfxPoolStatusTableView gEfxPoolEntryAndLoadStatePrefix;

static inline EfxPoolStatusEntryView *find(u32 handle)
{
    EfxPoolStatusEntryView *entry;
    EfxPoolStatusHandleBits *handleBits = (EfxPoolStatusHandleBits *)&handle;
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

u32 EfxPool_GetHandleStatus(u32 handle)
{
    EfxPoolStatusEntryView *entry;
    EfxPoolStatusInstanceView *instance;

    entry = find(handle);
    if (entry == 0) {
        return 0;
    }
    switch (entry->entryState) {
    case 0:
        return 0;
    case 2:
    case 3:
    case 4:
    case 8:
        return 1;
    case 5:
        return 2;
    case 7:
        return 5;
    }
    instance = entry->instance;
    if (instance == 0) {
        return 0;
    }
    if ((((u32)instance->h1f2 << 23) >> 31) == 0) {
        return 1;
    }
    switch (instance->playbackState) {
    case 0:
        return 4;
    case 1:
        return 3;
    case 2:
        return 3;
    case 3:
        return 5;
    case 4:
        return 4;
    case 5:
        return 4;
    case 6:
        return 4;
    }
    return 1;
}

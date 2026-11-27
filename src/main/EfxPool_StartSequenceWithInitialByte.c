#include "types.h"

typedef struct EfxPoolInitialByteHandleBits {
    u32 slotIndex : 6;
    u32 handleGeneration : 22;
    u32 handleType : 4;
} EfxPoolInitialByteHandleBits;

typedef struct EfxPoolInitialByteEntryView {
    u32 handle;
    u32 resourceGroupAddress;
    u8 *instance;
    u32 pad[2];
    u16 resourceId;
    u8 b16;
    u8 b17;
    struct EfxPoolInitialByteEntryView *next;
    struct EfxPoolInitialByteEntryView *prev;
    u32 pad2[2];
} EfxPoolInitialByteEntryView;

typedef struct {
    EfxPoolInitialByteEntryView entries[16];
    EfxPoolInitialByteEntryView *activeHead;
    EfxPoolInitialByteEntryView *activeTail;
    EfxPoolInitialByteEntryView *freeHead;
} EfxPoolInitialBytePoolPrefixView;

extern EfxPoolInitialBytePoolPrefixView gEfxPoolEntryAndLoadStatePrefix;
extern u32 EfxPool_StartSequence(u32, u32);

static inline EfxPoolInitialByteEntryView *find(u32 handle)
{
    EfxPoolInitialByteEntryView *entry;
    EfxPoolInitialByteHandleBits *handleBits = (EfxPoolInitialByteHandleBits *)&handle;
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

u32 EfxPool_StartSequenceWithInitialByte(u32 handle, u8 initialDataByte)
{
    EfxPoolInitialByteEntryView *entry;

    entry = find(handle);
    if (entry == 0) {
        return 0;
    }
    if (entry->instance == 0) {
        return 0;
    }
    entry->instance[0x10] = initialDataByte;
    entry->instance[0x1ef] = 1;
    return EfxPool_StartSequence(handle, 1);
}

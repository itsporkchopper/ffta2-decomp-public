#pragma opt_propagation off
#include "types.h"

typedef struct EfxPoolSequenceStartHandleBits {
    u32 slotIndex : 6;
    u32 handleGeneration : 22;
    u32 handleType : 4;
} EfxPoolSequenceStartHandleBits;

typedef struct EfxPoolSequenceStartEntryView {
    u32 handle;
    u32 resourceGroupAddress;
    u32 instanceAddress;
    u32 pad[2];
    u16 resourceId;
    u8 b16;
    u8 b17;
    struct EfxPoolSequenceStartEntryView *next;
    struct EfxPoolSequenceStartEntryView *prev;
    u32 pad2[2];
} EfxPoolSequenceStartEntryView;

typedef struct {
    EfxPoolSequenceStartEntryView entries[16];
} EfxPoolSequenceStartTableView;

extern EfxPoolSequenceStartTableView gEfxPoolEntryAndLoadStatePrefix;
extern s32 Efx_StartInstanceSequence(u32, s32);

static inline EfxPoolSequenceStartEntryView *find(u32 handle)
{
    EfxPoolSequenceStartEntryView *entry;
    EfxPoolSequenceStartHandleBits *handleBits = (EfxPoolSequenceStartHandleBits *)&handle;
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

BOOL EfxPool_StartSequence(u32 handle, s32 sequenceSelector)
{
    EfxPoolSequenceStartEntryView *entry;

    if (sequenceSelector <= 0) {
        return 0;
    }
    if (sequenceSelector >= 11) {
        return 0;
    }
    entry = find(handle);
    if (entry == 0) {
        return 0;
    }
    if (entry->instanceAddress == 0) {
        return 0;
    }
    { s32 sequenceStartResult; sequenceStartResult = Efx_StartInstanceSequence(entry->instanceAddress, sequenceSelector) == 0 ? 0 : (sequenceStartResult = 0, 1); return sequenceStartResult; }
}

#include "types.h"

typedef struct EfxSequenceSupportHandleBitsView {
    u32 slotIndex : 6;
    u32 mid : 22;
    u32 f : 4;
} EfxSequenceSupportHandleBitsView;

typedef struct EfxSequenceSupportPoolEntryView {
    u32 handle;
    u32 resourceGroupAddress;
    struct EfxSequenceSupportInstanceView *instance;
    u32 pad[7];
} EfxSequenceSupportPoolEntryView;

typedef struct {
    EfxSequenceSupportPoolEntryView entries[16];
} EfxSequenceSupportPoolEntryTableView;

typedef struct EfxSequenceSelectorLimitPrefixView {
    u8 pad[0x16];
    u8 lo : 4;
    u8 sequenceSelectorLimit : 4;
} EfxSequenceSelectorLimitPrefixView;

typedef struct EfxSequenceSupportInstanceView {
    u8 pad0[0x1d0];
    struct EfxSequenceSupportResourceGroupView *resourceGroup;
    u8 pad1d4[0x1c];
    u8 sequenceResourceIndex;
} EfxSequenceSupportInstanceView;

typedef struct EfxSequenceSupportResourceGroupView {
    u8 pad[0x20];
    EfxSequenceSelectorLimitPrefixView *sequenceResources[1];
} EfxSequenceSupportResourceGroupView;

typedef struct {
    u32 pad[2];
    EfxSequenceSupportInstanceView *instance;
} EfxSequenceSupportCommonEntryView;

extern EfxSequenceSupportPoolEntryTableView gEfxPoolEntryAndLoadStatePrefix;
extern EfxSequenceSupportCommonEntryView *EfxCommon_FindHandleEntry(u32);

static inline EfxSequenceSupportPoolEntryView *find(u32 handle)
{
    EfxSequenceSupportPoolEntryView *poolEntry;
    EfxSequenceSupportHandleBitsView *handleBits = (EfxSequenceSupportHandleBitsView *)&handle;
    if (handleBits->slotIndex >= 16) {
        poolEntry = 0;
    } else {
        poolEntry = &gEfxPoolEntryAndLoadStatePrefix.entries[handleBits->slotIndex];
        if (poolEntry->handle != handle) {
            poolEntry = 0;
        }
    }
    return poolEntry;
}

u32 Efx_IsSequenceSelectorSupported(s32 lookupKind, u32 effectHandle, u32 sequenceSelector)
{
    EfxSequenceSupportInstanceView *instance;

    switch (lookupKind) {
    case 0:
        instance = EfxCommon_FindHandleEntry(effectHandle)->instance;
        break;
    case 1:
    case 3:
        instance = find(effectHandle)->instance;
        break;
    }
    return sequenceSelector <= instance->resourceGroup->sequenceResources[instance->sequenceResourceIndex]->sequenceSelectorLimit;
}

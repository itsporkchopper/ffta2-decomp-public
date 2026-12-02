#ifndef EFX_POOL_ENTRIES_H
#define EFX_POOL_ENTRIES_H

#include "types.h"

typedef struct {
    u32 slotIndex : 6;
    u32 generation : 22;
    u32 type : 4;
} EfxPoolHandleBits;

typedef union {
    u32 value;
    EfxPoolHandleBits bits;
} EfxPoolHandle;

typedef struct EfxPoolEntry {
    EfxPoolHandle handle;
    void *resourceGroup;
    void *instance;
    u32 loadRequestIndex;
    u32 resourceByteCount;
    u16 resourceId;
    u8 state : 4;
    u8 stateHigh : 4;
    u8 reserved17;
    struct EfxPoolEntry *next;
    struct EfxPoolEntry *prev;
    u8 sequenceResourceIndex;
    u8 reserved21[3];
    u32 resourceKind;
} EfxPoolEntry;

typedef struct {
    EfxPoolEntry entries[16];
    EfxPoolEntry *activeHead;
    EfxPoolEntry *activeTail;
    EfxPoolEntry *freeHead;
    u32 handleGenerationCounter;
    u8 resourceLoadActive;
    u8 initializationClearedByte;
} EfxPoolEntryTable;

extern EfxPoolEntryTable gEfxPoolEntryAndLoadStatePrefix;

#endif

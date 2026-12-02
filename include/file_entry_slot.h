#ifndef FFTA2_FILE_ENTRY_SLOT_H
#define FFTA2_FILE_ENTRY_SLOT_H

#include "types.h"

enum { FILE_ENTRY_SLOT_COUNT = 0x60 };

typedef struct {
    s8 state;
    u8 queuePartition;
    u8 slotIndex;
    u8 compressionType;
    u32 archiveOffset;
    u32 sizeBytes;
    u32 packedReadScratchSize;
    u32 readDestinationAddress;
    u32 readOffset;
    u32 readSize;
    u32 packedReadScratchAddress;
} FileEntrySlot;

extern FileEntrySlot gFileEntries[FILE_ENTRY_SLOT_COUNT];

#endif

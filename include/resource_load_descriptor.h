#ifndef RESOURCE_LOAD_DESCRIPTOR_H
#define RESOURCE_LOAD_DESCRIPTOR_H

#include "types.h"

typedef struct {
    u8 type;
    u8 allocationHeapId;
    u8 padding02[2];
    u32 value;
} ResourceLoadDescriptor;

u32 ResourceLoad_Start(u32 descriptorsAddress, u32 descriptorCount, u32 receiverAddress);

#endif

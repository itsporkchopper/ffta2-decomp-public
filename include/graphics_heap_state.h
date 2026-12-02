#ifndef GRAPHICS_HEAP_STATE_H
#define GRAPHICS_HEAP_STATE_H

#include "types.h"

typedef struct {
    u32 baseAddress;
    u32 sizeBytes;
    u32 freeRegions;
    u32 allocatedRegions;
    u32 heapId;
} GraphicsHeapDescriptor;

typedef struct {
    GraphicsHeapDescriptor *textureHeap;
    GraphicsHeapDescriptor *paletteHeap;
    u32 glyphUploadEndAddress;
} GraphicsHeapRuntimeState;

typedef struct {
    GraphicsHeapDescriptor subBgCharacterHeaps[4];
    GraphicsHeapDescriptor heaps[15];
} GraphicsHeapDescriptorStorage;

typedef struct {
    u32 reserved00[2];
    u32 startAddress;
    u32 sizeBytes;
} GraphicsHeapFreeRegion;

typedef struct {
    u32 value;
    u32 precedingNextValue[4];
} GraphicsHeapFieldView;

extern GraphicsHeapDescriptorStorage gSubBgCharacterHeaps;
extern GraphicsHeapDescriptor gHeaps[15];
/* gGraphicsHeapRuntimeState is declared by each source that uses it:
   GraphicsHeapRuntimeStateData.c defines it, and
   GraphicsHeapSubBgCharacterRuntime.c needs an array of unknown extent. */
extern GraphicsHeapFieldView gGraphicsHeapSizes[];
extern GraphicsHeapFieldView gGraphicsHeapIds[];
extern GraphicsHeapFieldView gGraphicsHeapFreeLists[];
extern GraphicsHeapFieldView gGraphicsHeapUsedLists[];
extern u8 gHeapEntryPools[];

#endif

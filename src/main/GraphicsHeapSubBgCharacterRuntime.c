#include "graphics_heap_state.h"

/* Unknown extent: GraphicsHeap_SetGlyphUploadLinearBuffer does not match
   when the object's size is visible. */
extern GraphicsHeapRuntimeState gGraphicsHeapRuntimeState[];

extern u8 gGraphicsHeapDescriptors2Through10[];
extern u8 gGraphicsSharedTextureHeapRange[];
extern u8 gGraphicsHeapDescriptors11Through14[];
extern u8 gGraphicsSharedTextureHeapListsAndId[];
extern u32 gGraphicsHeapGlyphUploadCursor;

extern void MI_CpuFill8(void *, u32, u32);
extern void Mem_FreeThunk(void *);
extern u16 Scene_GetCurrentId(void);
extern void GraphicsHeap_FreeEntryPools(void);
extern void GraphicsHeap_ResetById(u32 heapIndex);
extern u32 GraphicsHeap_AllocTailById(s32 heapIndex, u32 sizeBytes);
extern GraphicsHeapFreeRegion *Pool_AllocEntryThunk(void *entryPool, u32 poolIndex, u32 entrySize);
extern void DList_Append(GraphicsHeapFreeRegion *region, void *head);
extern void DList_FreeAllToPool(void *, void *);
extern s32 Heap_SumRegionSizes(u32 headAddress);
extern void Heap_ResetDescriptor(GraphicsHeapDescriptor *, void *);
extern void Heap_ResetFreeRegions(void *, void *, u32);
extern u32 Heap_AllocHead(GraphicsHeapDescriptor *, u32, void *, u32);
extern u32 Heap_AllocTail(GraphicsHeapDescriptor *, u32, void *, u32);
extern u32 Heap_FreeAddress(GraphicsHeapDescriptor *, u32, void *, u32);
extern void TransferQueue_PushAndFree(u32, u32, u32, u32);
extern void TransferQueue_Push(u32, u32, u32, u32);
extern void SubBgChar_ResetHeap(u32 heapIndex);
extern u32 SubBgChar_AllocBytes(u32 heapIndex, u32 sizeBytes);
extern void SubBgChar_QueueTransfer(u32 bgIndex, u32 source, u32 destination, u32 byteCount, u32 freeSource);
extern void GXS_SetGraphicsMode(u32);
extern u32 FX_DivS32(u32, u32);
extern u32 G2S_GetBG0CharPtr(void);
extern u32 G2S_GetBG1CharPtr(void);
extern u32 G2S_GetBG2CharPtr(void);
extern u32 G2S_GetBG3CharPtr(void);

#pragma opt_lifetimes off
void GraphicsHeap_Shutdown(void) {
    u8 heapIndex = 0;
    goto c1;
b1:
    DList_FreeAllToPool(&gHeaps[heapIndex].freeRegions, gHeapEntryPools);
    DList_FreeAllToPool(&gHeaps[heapIndex].allocatedRegions, gHeapEntryPools);
    MI_CpuFill8(&gHeaps[heapIndex], 0, 0x14);
    heapIndex++;
c1:
    if (heapIndex < 0xf) goto b1;
    heapIndex = 0;
    goto c2;
b2:
    DList_FreeAllToPool(&gSubBgCharacterHeaps.subBgCharacterHeaps[heapIndex].freeRegions, gHeapEntryPools);
    DList_FreeAllToPool(&gSubBgCharacterHeaps.subBgCharacterHeaps[heapIndex].allocatedRegions, gHeapEntryPools);
    heapIndex++;
c2:
    if (heapIndex < 4) goto b2;
    if (gGraphicsHeapRuntimeState[0].textureHeap != 0) {
        DList_FreeAllToPool(&gGraphicsHeapRuntimeState[0].textureHeap->freeRegions, gHeapEntryPools);
        DList_FreeAllToPool(&gGraphicsHeapRuntimeState[0].textureHeap->allocatedRegions, gHeapEntryPools);
        Mem_FreeThunk(gGraphicsHeapRuntimeState[0].textureHeap);
        gGraphicsHeapRuntimeState[0].textureHeap = 0;
    }
    if (gGraphicsHeapRuntimeState[0].paletteHeap != 0) {
        DList_FreeAllToPool(&gGraphicsHeapRuntimeState[0].paletteHeap->freeRegions, gHeapEntryPools);
        DList_FreeAllToPool(&gGraphicsHeapRuntimeState[0].paletteHeap->allocatedRegions, gHeapEntryPools);
        Mem_FreeThunk(gGraphicsHeapRuntimeState[0].paletteHeap);
        gGraphicsHeapRuntimeState[0].paletteHeap = 0;
    }
    GraphicsHeap_FreeEntryPools();
}
#pragma opt_lifetimes reset

void GraphicsTransfer_QueueBuffer(u32 source, u32 destination, u32 byteCount, u32 freeSource) {
    if (freeSource != 0) {
        TransferQueue_PushAndFree(0, destination, source, byteCount);
    } else {
        TransferQueue_Push(0, destination, source, byteCount);
    }
}

void GraphicsTransfer_QueuePaletteBuffer(u32 source, u32 destination, u32 byteCount, u32 freeSource) {
    if (freeSource != 0) {
        TransferQueue_PushAndFree(1, destination, source, byteCount);
    } else {
        TransferQueue_Push(1, destination, source, byteCount);
    }
}

void GraphicsHeap_ResetById(u32 heapIndex) {
    if (Scene_GetCurrentId() == 9 && heapIndex == 1) {
        heapIndex = 8;
    }
    Heap_ResetDescriptor(&gHeaps[heapIndex], gHeapEntryPools);
}

s32 GraphicsHeap_GetFreeSizeById(u32 heapIndex) {
    if (Scene_GetCurrentId() == 9 && heapIndex == 1) {
        heapIndex = 8;
    }
    return Heap_SumRegionSizes(gGraphicsHeapFreeLists[heapIndex].value);
}

s32 GraphicsHeap_GetUsedSizeById(u32 heapIndex) {
    if (Scene_GetCurrentId() == 9 && heapIndex == 1) {
        heapIndex = 8;
    }
    return Heap_SumRegionSizes(gGraphicsHeapUsedLists[heapIndex].value);
}

u32 Heap_AllocById(s32 heapIndex, u32 sizeBytes) {
    sizeBytes = (sizeBytes + 15) & ~15;
    if (heapIndex == 2) {
        return GraphicsHeap_AllocTailById(heapIndex, sizeBytes);
    }
    if (Scene_GetCurrentId() == 9 && heapIndex == 1) {
        heapIndex = 8;
    }
    if (heapIndex < 8) {
        return Heap_AllocHead(&gHeaps[heapIndex], sizeBytes, gHeapEntryPools, 4);
    } else if (heapIndex < 13) {
        return Heap_AllocHead(&gHeaps[heapIndex], sizeBytes, gHeapEntryPools, 3);
    } else {
        return Heap_AllocHead(&gHeaps[heapIndex], sizeBytes, gHeapEntryPools, 6);
    }
}

u32 GraphicsHeap_AllocTailById(s32 heapIndex, u32 sizeBytes) {
    sizeBytes = (sizeBytes + 15) & ~15;
    if (Scene_GetCurrentId() == 9 && heapIndex == 1) {
        heapIndex = 8;
    }
    if (heapIndex < 8) {
        return Heap_AllocTail(&gHeaps[heapIndex], sizeBytes, gHeapEntryPools, 4);
    } else if (heapIndex < 13) {
        return Heap_AllocTail(&gHeaps[heapIndex], sizeBytes, gHeapEntryPools, 3);
    } else {
        return Heap_AllocTail(&gHeaps[heapIndex], sizeBytes, gHeapEntryPools, 6);
    }
}

u32 Heap_FreeById(s32 heapIndex, u32 *address) {
    u32 freed;
    if (Scene_GetCurrentId() == 9 && heapIndex == 1) {
        heapIndex = 8;
    }
    if (heapIndex < 8) {
        freed = Heap_FreeAddress(&gHeaps[heapIndex], *address, gHeapEntryPools, 4);
    } else if (heapIndex < 13) {
        freed = Heap_FreeAddress(&gHeaps[heapIndex], *address, gHeapEntryPools, 3);
    } else {
        freed = Heap_FreeAddress(&gHeaps[heapIndex], *address, gHeapEntryPools, 6);
    }
    if (freed != 0) {
        *address = -1;
    }
    return freed;
}

u32 GraphicsHeap_ResolveVramAddress(s32 heapIndex, u32 byteOffset) {
    if (Scene_GetCurrentId() == 9 && heapIndex == 1) {
        heapIndex = 8;
    }
    switch (heapIndex) {
    case 8:
    case 11:
        return byteOffset + 0x6820000;
    case 2:
        return byteOffset + 0x6800000;
    case 10:
        return byteOffset + gHeaps[heapIndex].baseAddress + 0x6600000;
    case 0: case 1:
    case 3: case 4: case 5: case 6: case 7: case 9:
    default:
        return 0;
    }
}

void GraphicsHeap_SetGlyphUploadLinearBuffer(u32 address, u32 byteCount)
{
    u32 endAddress = address + byteCount;
    gGraphicsHeapGlyphUploadCursor = address;
    gGraphicsHeapRuntimeState[0].glyphUploadEndAddress = endAddress;
}

u32 GraphicsHeap_GetAndAdvanceGlyphUploadCursor(u32 byteCount)
{
    u32 cursor = gGraphicsHeapGlyphUploadCursor;
    u32 nextCursor = cursor + byteCount;
    if (nextCursor <= gGraphicsHeapRuntimeState[0].glyphUploadEndAddress) {
        gGraphicsHeapGlyphUploadCursor = nextCursor;
        return cursor;
    }
    return cursor;
}

void GraphicsHeap_ConfigureDualScreenEffectLayout(void) {
    GraphicsHeapFreeRegion *freeRegion;
    Heap_ResetFreeRegions(gGraphicsHeapDescriptors2Through10, gHeapEntryPools, 4);
    Heap_ResetFreeRegions(gGraphicsSharedTextureHeapRange, gHeapEntryPools, 4);
    Heap_ResetFreeRegions(gGraphicsHeapDescriptors11Through14, gHeapEntryPools, 3);
    GraphicsHeap_ResetById(1);
    gHeaps[1].baseAddress = 0x18000;
    gHeaps[1].sizeBytes = 0x28000;
    freeRegion = Pool_AllocEntryThunk(gHeapEntryPools, 4, 0x14);
    freeRegion->startAddress = gHeaps[1].baseAddress;
    freeRegion->sizeBytes = gHeaps[1].sizeBytes;
    DList_Append(freeRegion, gGraphicsSharedTextureHeapListsAndId);
    gHeaps[1].heapId = 1;
}

void GraphicsHeap_RestoreAfterDualScreenEffect(void) {
    GraphicsHeapFreeRegion *freeRegion;
    Heap_ResetFreeRegions(gGraphicsSharedTextureHeapRange, gHeapEntryPools, 4);
    GraphicsHeap_ResetById(1);
    gHeaps[1].baseAddress = 0x40000;
    gHeaps[1].sizeBytes = 0x14000;
    freeRegion = Pool_AllocEntryThunk(gHeapEntryPools, 4, 0x14);
    freeRegion->startAddress = gHeaps[1].baseAddress;
    freeRegion->sizeBytes = gHeaps[1].sizeBytes;
    DList_Append(freeRegion, gGraphicsSharedTextureHeapListsAndId);
    gHeaps[1].heapId = 1;
}

#define D (*(vu32 *)0x04001000)
#define BG(n) (*(vu16 *)(0x04001008 + (n) * 2))
#define SETUP(p0, p1, p2, p3, v0, v1, v2, v3) \
    GXS_SetGraphicsMode(0); \
    D = (D & 0xffcfffef) | 0x10; \
    D = (D & ~0x1f00) | 0x1f00; \
    D = D & ~0xe000; \
    BG(0) = (BG(0) & ~3) | (p0); BG(0) = BG(0) & ~0x40; \
    BG(1) = (BG(1) & ~3) | (p1); BG(1) = BG(1) & ~0x40; \
    BG(2) = (BG(2) & ~3) | (p2); BG(2) = BG(2) & ~0x40; \
    BG(3) = (BG(3) & ~3) | (p3); BG(3) = BG(3) & ~0x40; \
    BG(0) = (BG(0) & 0x43) | (v0); \
    BG(1) = (BG(1) & 0x43) | (v1); \
    BG(2) = (BG(2) & 0x43) | (v2); \
    BG(3) = (BG(3) & 0x43) | (v3)
void Bg_ConfigureSubLayout(u32 mode) {
    switch (mode) {
    case 0:
        SETUP(3, 0, 2, 0, 0x4, 0x10c, 0xc214, 0x861c);
        break;
    case 1:
        SETUP(3, 2, 1, 0, 0x84, 0x184, 0x214, 0x314);
        break;
    case 3:
        SETUP(3, 2, 1, 0, 0x4, 0x10c, 0x204, 0x31c);
        break;
    case 2:
        SETUP(2, 0, 3, 1, 0x4, 0x10c, 0x204, 0x31c);
        break;
    case 4:
        SETUP(3, 0, 2, 1, 0x4, 0x10c, 0x204, 0x4314);
        break;
    case 5:
        SETUP(3, 2, 1, 0, 0x84, 0x10c, 0x294, 0x31c);
        break;
    }
}

void SubBgChar_ResetHeap(u32 heapIndex) {
    Heap_ResetDescriptor(&gSubBgCharacterHeaps.subBgCharacterHeaps[heapIndex], gHeapEntryPools);
}

u32 SubBgChar_AllocBytes(u32 heapIndex, u32 sizeBytes) {
    return Heap_AllocHead(&gSubBgCharacterHeaps.subBgCharacterHeaps[heapIndex], sizeBytes, gHeapEntryPools, 3);
}

#pragma opt_propagation off

u16 SubBgChar_AllocTiles(u32 bgIndex, u32 tileCount) {
    u32 byteOffset = Heap_AllocHead(&gSubBgCharacterHeaps.subBgCharacterHeaps[bgIndex], tileCount << 5, gHeapEntryPools, 3);
    return FX_DivS32(byteOffset - gSubBgCharacterHeaps.subBgCharacterHeaps[bgIndex].baseAddress, 0x20);
}
#pragma opt_propagation reset

u32 SubBgChar_FreeAddress(u32 heapIndex, u32 address) {
    if (address == -1) {
        return 0;
    }
    return Heap_FreeAddress(&gSubBgCharacterHeaps.subBgCharacterHeaps[heapIndex], address, gHeapEntryPools, 3);
}

u32 SubBgChar_FreeTiles(u32 bgIndex, u32 tileIndex) {
    return Heap_FreeAddress(&gSubBgCharacterHeaps.subBgCharacterHeaps[bgIndex], gSubBgCharacterHeaps.subBgCharacterHeaps[bgIndex].baseAddress + (tileIndex << 5), gHeapEntryPools, 3);
}

void SubBgChar_QueueTransfer(u32 bgIndex, u32 source, u32 destination, u32 byteCount, u32 freeSource) {
    if (freeSource != 0) {
        switch (bgIndex) {
        case 0: TransferQueue_PushAndFree(0x14, destination, source, byteCount); return;
        case 1: TransferQueue_PushAndFree(0x15, destination, source, byteCount); return;
        case 2: TransferQueue_PushAndFree(0x16, destination, source, byteCount); return;
        case 3: TransferQueue_PushAndFree(0x17, destination, source, byteCount); return;
        }
    } else {
        switch (bgIndex) {
        case 0: TransferQueue_Push(0x14, destination, source, byteCount); return;
        case 1: TransferQueue_Push(0x15, destination, source, byteCount); return;
        case 2: TransferQueue_Push(0x16, destination, source, byteCount); return;
        case 3: TransferQueue_Push(0x17, destination, source, byteCount); return;
        }
    }
}

u32 SubBgChar_GetAddress(u32 bgIndex, u32 byteOffset) {
    u32 address = 0;
    switch (bgIndex) {
    case 0: address = byteOffset + gSubBgCharacterHeaps.subBgCharacterHeaps[bgIndex].baseAddress + G2S_GetBG0CharPtr(); break;
    case 1: address = byteOffset + gSubBgCharacterHeaps.subBgCharacterHeaps[bgIndex].baseAddress + G2S_GetBG1CharPtr(); break;
    case 2: address = byteOffset + gSubBgCharacterHeaps.subBgCharacterHeaps[bgIndex].baseAddress + G2S_GetBG2CharPtr(); break;
    case 3: address = byteOffset + gSubBgCharacterHeaps.subBgCharacterHeaps[bgIndex].baseAddress + G2S_GetBG3CharPtr(); break;
    }
    return address;
}

// linker-alias: gSubBgCharacterHeapSizes gSubBgCharacterHeaps 0x4 .bss
// linker-alias: gHeaps gSubBgCharacterHeaps 0x50 .bss
// linker-alias: gGraphicsHeapSizes gSubBgCharacterHeaps 0x54 .bss
// linker-alias: gGraphicsHeapFreeLists gSubBgCharacterHeaps 0x58 .bss
// linker-alias: gGraphicsHeapUsedLists gSubBgCharacterHeaps 0x5c .bss
// linker-alias: gGraphicsHeapIds gSubBgCharacterHeaps 0x60 .bss
// linker-alias: gGraphicsSharedTextureHeapRange gSubBgCharacterHeaps 0x64 .bss
// linker-alias: gGraphicsSharedTextureHeapListsAndId gSubBgCharacterHeaps 0x6c .bss
// linker-alias: gGraphicsHeapDescriptors2Through10 gSubBgCharacterHeaps 0x78 .bss
// linker-alias: gGraphicsHeapDescriptors11Through14 gSubBgCharacterHeaps 0x12c .bss
GraphicsHeapDescriptorStorage gSubBgCharacterHeaps;
u32 gGraphicsHeapGlyphUploadCursor = 0xffffffff;

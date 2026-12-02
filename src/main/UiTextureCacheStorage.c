#include "ui_texture_cache.h"

typedef struct {
    u8 requestPointers[8];
    u8 state;
    u8 previousState;
} UiTextureLoadRequestStatusView;

extern s32 gUiTextureSharedPixelPoolOffset[];
extern void MI_CpuFill8(void *, u32, u32);
extern s32 strcmp(const char *, const char *);
extern void String_CopyTerminated(char *, char *, u32);
extern u32 Heap_FreeById(s32, u32 *);
extern u32 Heap_AllocById(s32, u32);
extern u32 Mem_AllocFromHeap(u32, s32, u32, s32);
extern void GraphicsTransfer_QueueBuffer(u32, u32, u32, u32);
extern void GraphicsTransfer_QueuePaletteBuffer(u32, u32, u32, u32);
extern s32 UiTexture_ReserveSharedPixelPoolSlot(s32);
extern BOOL GraphicsTransferQueue_ContainsTransfer(u32, u32);
extern void UiTexture_ClearTrackedAddress(s32);
extern void Mem_Free(u32);

void UiTexture_Release(UiTextureCacheEntry *texture);
void UiTexture_ReleaseStorage(UiTextureCacheEntry *texture);

UiTextureCacheStorage gUiTextureCache;

void UiTexture_InitCache(void) {
    UiTextureCacheEntry *p = gUiTextureCache.entries;
    s32 i;
    s32 paletteCacheIndex;
    MI_CpuFill8(p, 0, 0xc64);
    i = 0;
    goto cond;
body:
    p->pixelAddress = -1;
    paletteCacheIndex = 0;
    goto jcond;
jbody:
    p->palettes[paletteCacheIndex].paletteAddress = -1;
    paletteCacheIndex++;
jcond:
    if (paletteCacheIndex < 8) goto jbody;
    i++;
    p++;
cond:
    if (i < 0x18) goto body;
    MI_CpuFill8(gUiTextureSharedPixelPoolOffset, 0, 0x10);
    gUiTextureSharedPixelPoolOffset[0] = -1;
}

void UiTexture_ReleaseAll(void) {
    UiTextureCacheEntry *p = gUiTextureCache.entries;
    s32 i = 0;
    goto cond;
body:
    UiTexture_Release(p);
    i++;
    p++;
cond:
    if (i < 0x18) goto body;
}

UiTextureCacheEntry *UiTexture_ReserveCacheEntry(u8 *name) {
    s32 i;
    UiTextureCacheEntry *cacheEntry;
    cacheEntry = gUiTextureCache.entries;
    i = 0;
    goto cond;
body:
    if ((cacheEntry->flags & 1) == 0) goto found;
    if (strcmp((const char *)cacheEntry->name, (const char *)name) == 0) {
        return 0;
    }
    i++;
    cacheEntry++;
cond:
    if (i < 0x18) goto body;
found:
    if (i == 0x18) {
        return 0;
    }
    cacheEntry->flags = 1;
    String_CopyTerminated((char *)cacheEntry->name, (char *)name, 0x18);
    gUiTextureCache.entryCount++;
    return cacheEntry;
}

void UiTexture_Release(UiTextureCacheEntry *texture) {
    s32 i;
    UiTextureCacheEntry *p = gUiTextureCache.entries;
    if (texture == 0) {
        return;
    }
    i = 0;
    goto cond;
body:
    if (p == texture) goto done;
    i++;
    p++;
cond:
    if (i < 0x18) goto body;
done:
    UiTexture_ReleaseStorage(texture);
    gUiTextureCache.entryCount--;
}

s32 UiTexture_GetPixelHeapId(u32 selector) {
    switch (selector) {
    case 2: return 8;
    case 3: return 1;
    case 4: return 0xb;
    case 1: return 0xd;
    default: return -1;
    }
}

u32 UiTexture_GetPaletteHeapId(u32 selector) {
    switch (selector) {
    case 4: return 0xc;
    case 1: return 0xe;
    default: return 9;
    }
}

void UiTexture_AllocateAndQueuePixelUpload(UiTextureCacheEntry *textureEntry, u32 storageSelector, u32 remainingByteCount) {
    s32 r = UiTexture_GetPixelHeapId(storageSelector);
    u32 chunkByteCount;
    s32 destinationAddress;
    u32 sourceAddress;
    if (remainingByteCount == 0) {
        return;
    }
    if ((textureEntry->flags & 0x100) == 0) {
        r = Heap_AllocById(r, remainingByteCount);
    } else {
        r = UiTexture_ReserveSharedPixelPoolSlot(remainingByteCount);
    }
    textureEntry->pixelAddress = r;
    destinationAddress = ((volatile UiTextureCacheEntry *)textureEntry)->pixelAddress;
    if (destinationAddress == -1) {
        return;
    }
    sourceAddress = textureEntry->pixelSourceAddress;
    for (;;) {
        if (remainingByteCount > 0x2000) {
            chunkByteCount = 0x2000;
            remainingByteCount -= 0x2000;
        } else {
            chunkByteCount = remainingByteCount;
            remainingByteCount = 0;
        }
        GraphicsTransfer_QueueBuffer(sourceAddress, destinationAddress, chunkByteCount, 0);
        if (remainingByteCount == 0) {
            textureEntry->lastPixelTransferSource = sourceAddress;
            textureEntry->lastPixelTransferDestination = destinationAddress;
            return;
        }
        sourceAddress += chunkByteCount;
        destinationAddress += chunkByteCount;
    }
}

void UiTexture_ReleasePixelAddress(UiTextureCacheEntry *texture, u32 selector) {
    s32 heapId = UiTexture_GetPixelHeapId(selector);
    if (texture->pixelAddress == -1) {
        return;
    }
    if ((texture->flags & 0x100) == 0) {
        Heap_FreeById(heapId, (u32 *)&texture->pixelAddress);
    } else {
        UiTexture_ClearTrackedAddress(texture->pixelAddress);
    }
    texture->pixelAddress = -1;
}

void UiTexture_AllocateAndQueuePaletteUpload(UiTexturePaletteCacheEntry *paletteEntry, u32 storageSelector, u32 paletteByteCount) {
    s32 heapIndex = UiTexture_GetPaletteHeapId(storageSelector);
    s32 paletteAddress;
    if (paletteByteCount == 0) {
        return;
    }
    paletteEntry->paletteAddress = Heap_AllocById(heapIndex, (paletteByteCount + 0xf) & ~0xf);
    paletteAddress = paletteEntry->paletteAddress;
    if (paletteAddress == -1) {
        return;
    }
    GraphicsTransfer_QueuePaletteBuffer(paletteEntry->sourceAddress, paletteAddress, paletteByteCount, 0);
}

void UiTexture_ReleasePaletteAddress(UiTexturePaletteCacheEntry *paletteAddressSlot, u32 selector) {
    s32 heapId = UiTexture_GetPaletteHeapId(selector);
    if (paletteAddressSlot->paletteAddress == -1) {
        return;
    }
    Heap_FreeById(heapId, (u32 *)&paletteAddressSlot->paletteAddress);
    paletteAddressSlot->paletteAddress = -1;
}

u32 UiTexture_ResolveHardwareFormat(UiTextureDescriptor *textureDescriptor) {
    switch (textureDescriptor->format) {
    case 0: return 2;
    case 1: return 3;
    case 2: return 4;
    case 4: return 1;
    case 5: return 6;
    default: return 0;
    }
}

u32 UiTexture_GetWidthExponent(UiTextureDescriptor *textureDescriptor) {
    if (textureDescriptor == 0) {
        return 0;
    }
    switch (textureDescriptor->width) {
    case 0: return 0;
    case 8: return 0;
    case 0x10: return 1;
    case 0x20: return 2;
    case 0x40: return 3;
    case 0x80: return 4;
    case 0x100: return 5;
    case 0x200: return 6;
    case 0x400: return 7;
    default: return 0;
    }
}

u32 UiTexture_GetPaddedHeight(UiTextureDescriptor *textureDescriptor) {
    u32 descriptorHeight;
    if (textureDescriptor == 0) {
        return 0;
    }
    descriptorHeight = textureDescriptor->height;
    if (descriptorHeight <= 8) return 8;
    if (descriptorHeight <= 0x10) return 0x10;
    if (descriptorHeight <= 0x20) return 0x20;
    if (descriptorHeight <= 0x40) return 0x40;
    if (descriptorHeight <= 0x80) return 0x80;
    if (descriptorHeight <= 0x100) return 0x100;
    if (descriptorHeight <= 0x200) return 0x200;
    if (descriptorHeight <= 0x400) return 0x400;
    return 0;
}

u32 UiTexture_GetHeightExponent(UiTextureDescriptor *textureDescriptor) {
    if (textureDescriptor == 0) {
        return 0;
    }
    switch ((s32)UiTexture_GetPaddedHeight(textureDescriptor)) {
    case 0: return 0;
    case 8: return 0;
    case 0x10: return 1;
    case 0x20: return 2;
    case 0x40: return 3;
    case 0x80: return 4;
    case 0x100: return 5;
    case 0x200: return 6;
    case 0x400: return 7;
    default: return 0;
    }
}

s32 UiTexture_GetPixelDataSize(UiTextureDescriptor *textureDescriptor) {
    s32 pixelCount;
    if (textureDescriptor == 0) {
        return 0;
    }
    pixelCount = textureDescriptor->width * textureDescriptor->height;
    switch (textureDescriptor->format) {
    case 2: return pixelCount >> 2;
    case 3: return pixelCount >> 1;
    }
    return pixelCount;
}

u32 UiTexture_GetPaletteBankByteSize(UiTextureDescriptor *textureDescriptor) {
    if (textureDescriptor == 0) {
        return 0;
    }
    switch (textureDescriptor->format) {
    case 2: return 8;
    case 3: return 0x20;
    case 4: return 0x200;
    case 1: return 0x40;
    case 6: return 0x10;
    default: return 0;
    }
}

#pragma push
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void UiTexture_PrepareDataAndQueueUploads(UiTextureCacheEntry *textureEntry, UiTextureRegion *fileData, u32 storageSelector) {
    s32 i;
    s32 n;
    s32 transferByteCount;
    s32 m;
    s32 fl;
    if (textureEntry == 0 || fileData == 0) {
        return;
    }
    textureEntry->flags |= 2;
    textureEntry->storageSelector = storageSelector;
    if (textureEntry->fileBuffer != 0) {
        Mem_Free((u32)textureEntry->fileBuffer);
        textureEntry->fileBuffer = 0;
    }
    if (textureEntry->flags & 0x10) {
        textureEntry->header.descriptor.format = UiTexture_ResolveHardwareFormat(&textureEntry->header.descriptor);
        textureEntry->fileBuffer = 0;
        textureEntry->pixelSourceAddress = (u32)fileData;
        textureEntry->palettes[0].sourceAddress = 0;
    } else if (textureEntry->flags & 0x40) {
        textureEntry->pixelSourceAddress = (u32)fileData;
        n = textureEntry->header.descriptor.regionCount << 3;
        m = n;
        fl = n < 0 ? 0 : (m = n, 1);
        textureEntry->fileBuffer = (UiTextureRegion *)Mem_AllocFromHeap(3, m >= 0 ? m : -m, 2, fl);
        i = 0;
        goto c1;
    b1:
        { UiTextureRegion *region = textureEntry->fileBuffer + i; region->x = 0; region->y = i << 4; region->width = 0x10; region->height = 0x10; }
        i++;
    c1:
        if (i < textureEntry->header.descriptor.regionCount) goto b1;
    } else if (textureEntry->flags & 0x200) {
        textureEntry->pixelSourceAddress = (u32)fileData;
        n = textureEntry->header.descriptor.regionCount << 3;
        m = n;
        fl = n < 0 ? 0 : (m = n, 1);
        textureEntry->fileBuffer = (UiTextureRegion *)Mem_AllocFromHeap(3, m >= 0 ? m : -m, 2, fl);
        i = 0;
        goto c2;
    b2:
        { UiTextureRegion *region = textureEntry->fileBuffer + i; region->x = 0; region->y = i << 4; region->width = 0x40; region->height = 0x10; }
        i++;
    c2:
        if (i < textureEntry->header.descriptor.regionCount) goto b2;
    } else {
        textureEntry->header.raw = *fileData;
        textureEntry->header.descriptor.format = UiTexture_ResolveHardwareFormat(&textureEntry->header.descriptor);
        if (textureEntry->flags & 0x20) {
            textureEntry->header.descriptor.regionCount <<= 1;
        }
        n = textureEntry->header.descriptor.regionCount << 3;
        m = n;
        fl = n < 0 ? 0 : (m = n, 1);
        textureEntry->fileBuffer = (UiTextureRegion *)Mem_AllocFromHeap(3, m >= 0 ? m : -m, 2, fl);
        {
            UiTextureRegion *sourceRegion = fileData + 1;
            UiTextureRegion *destinationRegion = textureEntry->fileBuffer;
            i = 0;
            goto c3;
        b3:
            *destinationRegion++ = *sourceRegion++;
            i++;
        c3:
            if (i < textureEntry->header.descriptor.regionCount) goto b3;
        }
        textureEntry->pixelSourceAddress = (u32)((u8 *)fileData + ((textureEntry->header.descriptor.regionCount << 3) + 8));
        textureEntry->palettes[0].sourceAddress = textureEntry->pixelSourceAddress + UiTexture_GetPixelDataSize(&textureEntry->header.descriptor);
    }
    textureEntry->widthExponent = UiTexture_GetWidthExponent(&textureEntry->header.descriptor);
    textureEntry->heightExponent = UiTexture_GetHeightExponent(&textureEntry->header.descriptor);
    textureEntry->paletteBankByteSize = UiTexture_GetPaletteBankByteSize(&textureEntry->header.descriptor);
    transferByteCount = UiTexture_GetPixelDataSize(&textureEntry->header.descriptor);
    UiTexture_ReleasePixelAddress(textureEntry, storageSelector);
    UiTexture_AllocateAndQueuePixelUpload(textureEntry, storageSelector, transferByteCount);
    transferByteCount = textureEntry ? textureEntry->header.descriptor.initialPaletteByteCount : 0;
    UiTexture_ReleasePaletteAddress(&textureEntry->palettes[0], storageSelector);
    UiTexture_AllocateAndQueuePaletteUpload(&textureEntry->palettes[0], storageSelector, transferByteCount);
}
#pragma pop

#pragma push
#pragma opt_strength_reduction off
s32 UiTexture_PollTransfers(UiTextureCacheEntry *texture) {
    UiTexturePaletteCacheEntry *transfers;
    UiTexturePaletteCacheEntry *transfer;
    s32 i;
    s32 transferSource, transferDestination;
    if (texture == 0) {
        return 1;
    }
    transferSource = texture->lastPixelTransferSource;
    transferDestination = texture->lastPixelTransferDestination;
    if (transferSource != 0 && transferDestination != -1) {
        if (GraphicsTransferQueue_ContainsTransfer(transferSource, transferDestination) != 0) {
            return 0;
        }
    }
    i = 0;
    texture->pixelSourceAddress = i;
    texture->lastPixelTransferSource = i;
    transfers = texture->palettes;
    goto cond;
body:
    transfer = &transfers[i];
    transferSource = transfer->sourceAddress;
    transferDestination = transfers[i].paletteAddress;
    if (transferSource != 0 && transferDestination != -1) {
        if (GraphicsTransferQueue_ContainsTransfer(transferSource, transferDestination) != 0) {
            return 0;
        }
    }
    transfer->sourceAddress = 0;
    i++;
cond:
    if (i < 8) goto body;
    texture->flags |= 4;
    texture->loadRequest = 0;
    return 1;
}
#pragma pop

void UiTexture_ReleaseStorage(UiTextureCacheEntry *texture) {
    UiTexturePaletteCacheEntry *paletteAddressSlot;
    s32 i;
    UiTextureLoadRequestStatusView *loadRequest;
    if (texture == 0) {
        return;
    }
    loadRequest = texture->loadRequest;
    if (loadRequest != 0) {
        loadRequest->previousState = loadRequest->state;
        loadRequest->state = 3;
        texture->loadRequest = 0;
    }
    paletteAddressSlot = texture->palettes;
    UiTexture_ReleasePixelAddress(texture, texture->storageSelector);
    i = 0;
    goto cond;
body:
    UiTexture_ReleasePaletteAddress(paletteAddressSlot, texture->storageSelector);
    i++;
    paletteAddressSlot++;
cond:
    if (i < 8) goto body;
    texture->flags = 0;
    texture->name[0] = 0;
    if (texture->fileBuffer == 0) {
        return;
    }
    Mem_Free((u32)texture->fileBuffer);
    texture->fileBuffer = 0;
}

void UiTexture_QueuePixelUpload(UiTextureCacheEntry *textureEntry, s32 pixelSourceAddress) {
    s32 n;
    s32 chunkByteCount;
    s32 destinationAddress;
    s32 sourceAddress;
    if (textureEntry == 0) {
        return;
    }
    textureEntry->pixelSourceAddress = pixelSourceAddress;
    n = UiTexture_GetPixelDataSize(&textureEntry->header.descriptor);
    destinationAddress = textureEntry->pixelAddress;
    if (destinationAddress == -1) {
        return;
    }
    sourceAddress = textureEntry->pixelSourceAddress;
top:
    if (n > 0x2000) {
        chunkByteCount = 0x2000;
        n -= 0x2000;
    } else {
        chunkByteCount = n;
        n = 0;
    }
    GraphicsTransfer_QueueBuffer(sourceAddress, destinationAddress, chunkByteCount, 0);
    if (n == 0) {
        textureEntry->lastPixelTransferSource = sourceAddress;
        textureEntry->lastPixelTransferDestination = destinationAddress;
        return;
    }
    sourceAddress += chunkByteCount;
    destinationAddress += chunkByteCount;
    goto top;
}

void UiTexture_QueuePaletteSlotUpload(UiTextureCacheEntry *textureEntry, s32 sourceAddress, s32 paletteByteCount, s32 paletteSlotIndex) {
    UiTexturePaletteCacheEntry *e;
    if (textureEntry == 0) {
        return;
    }
    if (paletteSlotIndex < 0) {
        paletteSlotIndex = 0;
    } else if (paletteSlotIndex > 7) {
        paletteSlotIndex = 7;
    }
    if ((textureEntry->flags & 0x28) != 0 && paletteSlotIndex == 0) {
        return;
    }
    e = textureEntry->palettes;
    e[paletteSlotIndex].sourceAddress = sourceAddress;
    if (e[paletteSlotIndex].paletteAddress == -1) {
        return;
    }
    GraphicsTransfer_QueuePaletteBuffer(e[paletteSlotIndex].sourceAddress, e[paletteSlotIndex].paletteAddress, paletteByteCount, 0);
}

UiTextureCacheEntry *UiTexture_FindByName(s32 name) {
    UiTextureCacheEntry *p;
    s32 i;
    p = gUiTextureCache.entries;
    i = 0;
    goto cond;
body:
    if (strcmp((const char *)p->name, (const char *)name) == 0) {
        return p;
    }
    i++;
    p++;
cond:
    if (i < 0x18) goto body;
    return 0;
}

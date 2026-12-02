#include "types.h"
typedef struct { u16 initialPaletteByteCount, width, height; u8 format, regionCount; u8 pad[4]; u16 flags; u8 pad2[0xa]; void *loadRequest; u8 pad3[0x24]; void *paletteSourceAddress; } UiTextureCacheEntryView;
typedef struct { s32 f0; u8 *payload; u8 state; u8 f9; u8 requestKind; u8 fb; u8 textureFlags; u8 pad[3]; s32 completionTarget; UiTextureCacheEntryView *destinationTexture; } UiResourceLoadRequestView;
extern UiTextureCacheEntryView *UiTexture_FindByName(s32);
extern UiTextureCacheEntryView *UiTexture_ReserveCacheEntry(s32);
extern UiResourceLoadRequestView *UiResource_GetFreeLoadRequest(void);
extern void UiTexture_PrepareDataAndQueueUploads(UiTextureCacheEntryView *, s32, u32);
extern void *ItemIcon_GetPaletteData(void);
extern s32 UiTexture_GetPixelDataSize(UiTextureCacheEntryView *);
extern u8 *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
UiTextureCacheEntryView *ItemIcon_CreateTextureStrip(s32 name, u8 rowCount, u8 textureFlags)
{
    UiTextureCacheEntryView *newEntry;
    UiTextureCacheEntryView *textureEntry;
    UiResourceLoadRequestView *loadRequest;
    s32 pixelByteCount;
    s32 fromFront;
    s32 m;
    u8 *pixelBuffer;
    textureEntry = UiTexture_FindByName(name);
    if (textureEntry != 0) return textureEntry;
    newEntry = UiTexture_ReserveCacheEntry(name);
    loadRequest = UiResource_GetFreeLoadRequest();
    loadRequest->state = 2;
    loadRequest->requestKind = 3;
    loadRequest->destinationTexture = newEntry;
    loadRequest->textureFlags = textureFlags;
    newEntry->width = 0x10;
    newEntry->height = rowCount << 4;
    newEntry->initialPaletteByteCount = 0x60;
    newEntry->format = 3;
    newEntry->regionCount = rowCount;
    newEntry->paletteSourceAddress = ItemIcon_GetPaletteData();
    newEntry->flags |= 0x40;
    newEntry->flags &= ~4;
    pixelByteCount = UiTexture_GetPixelDataSize(newEntry);
    m = pixelByteCount;
    fromFront = pixelByteCount < 0 ? 0 : (m = pixelByteCount, 1);
    pixelBuffer = Mem_AllocFromHeap(5, m >= 0 ? m : -m, 2, fromFront);
    MI_CpuFill8(pixelBuffer, 0, m);
    loadRequest->payload = pixelBuffer;
    UiTexture_PrepareDataAndQueueUploads(loadRequest->destinationTexture, (s32)pixelBuffer, loadRequest->textureFlags);
    newEntry->loadRequest = loadRequest;
    return newEntry;
}

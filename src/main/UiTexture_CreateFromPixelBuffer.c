#include "types.h"
typedef struct { u16 a, b; } Pt;
typedef struct { Pt p0, p1; } UiTextureHeaderView;
typedef struct { UiTextureHeaderView header; u8 pad[4]; u16 flags; u8 pad2[0xa]; void *loadRequest; } UiTextureCacheEntryView;
typedef struct { s32 f0; s32 f4; u8 state; u8 f9; u8 requestKind; u8 fb; u8 textureFlags; u8 pad[3]; s32 completionTarget; UiTextureCacheEntryView *destinationTexture; } UiResourceLoadRequestView;
extern UiTextureCacheEntryView *UiTexture_FindByName(s32);
extern UiTextureCacheEntryView *UiTexture_ReserveCacheEntry(s32);
extern UiResourceLoadRequestView *UiResource_GetFreeLoadRequest(void);
extern void UiTexture_PrepareDataAndQueueUploads(UiTextureCacheEntryView *, s32, u32);
UiTextureCacheEntryView *UiTexture_CreateFromPixelBuffer(UiTextureHeaderView *sourceHeader, s32 pixelData, s32 name, u8 textureFlags) {
    UiTextureCacheEntryView *texture = UiTexture_FindByName(name);
    UiResourceLoadRequestView *loadRequest;
    if (texture == 0) {
        texture = UiTexture_ReserveCacheEntry(name);
    } else if ((texture->flags & 0x10) == 0) {
        return 0;
    }
    loadRequest = UiResource_GetFreeLoadRequest();
    loadRequest->state = 2;
    loadRequest->requestKind = 3;
    loadRequest->destinationTexture = texture;
    loadRequest->textureFlags = textureFlags;
    texture->header.p0 = sourceHeader->p0;
    texture->header.p1 = sourceHeader->p1;
    texture->header.p0.a = 0;
    ((u8 *)texture)[7] = 0;
    texture->flags |= 0x10;
    texture->flags &= ~4;
    UiTexture_PrepareDataAndQueueUploads(loadRequest->destinationTexture, pixelData, loadRequest->textureFlags);
    texture->loadRequest = loadRequest;
    return texture;
}

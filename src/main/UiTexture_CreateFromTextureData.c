#include "types.h"
typedef struct { u8 pad[0xc]; u16 flags; u8 pad2[0xa]; void *loadRequest; } UiTextureCacheEntryView;
typedef struct { s32 f0; s32 f4; u8 state; u8 f9; u8 requestKind; u8 fb; u8 textureFlags; u8 pad[3]; s32 f10; UiTextureCacheEntryView *destinationTexture; } UiResourceLoadRequestView;
extern UiTextureCacheEntryView *UiTexture_ReserveCacheEntry(s32);
extern UiResourceLoadRequestView *UiResource_GetFreeLoadRequest(void);
extern void UiTexture_PrepareDataAndQueueUploads(UiTextureCacheEntryView *, s32, u32);
UiTextureCacheEntryView *UiTexture_CreateFromTextureData(s32 textureData, s32 name, u32 storageSelector) {
    UiTextureCacheEntryView *texture = UiTexture_ReserveCacheEntry(name);
    UiResourceLoadRequestView *request = UiResource_GetFreeLoadRequest();
    request->state = 2;
    request->requestKind = 1;
    request->destinationTexture = texture;
    request->textureFlags = storageSelector;
    UiTexture_PrepareDataAndQueueUploads(request->destinationTexture, textureData, storageSelector & 0xff);
    texture->flags |= 8;
    texture->loadRequest = request;
    return texture;
}

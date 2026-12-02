#include "types.h"
typedef struct { u8 pad[0xc]; u16 flags; u8 pad2[0x2a]; s32 pixelAddress; } UiTextureCacheEntryView;
typedef struct { s32 f0; s32 f4; u8 f8; u8 f9; u8 requestKind; u8 fb; u8 textureFlags; u8 pad[3]; s32 completionTarget; UiTextureCacheEntryView *destinationTexture; } UiResourceLoadRequestView;
typedef struct { u8 pad[0x18]; void *loadRequest; } UiTextureLoadRequestSlotView;
extern UiTextureCacheEntryView *UiTexture_FindByName(s32);
extern UiTextureCacheEntryView *UiTexture_ReserveCacheEntry(s32);
extern s32 UiTexture_UsesLocalizedPath(s32);
extern s32 Language_GetResourceCode(void);
extern void OS_SPrintf(void *, const char *, ...);
struct UiResourceLoadRequestStorage;
extern struct UiResourceLoadRequestStorage *UiResource_BeginFileLoadRequest(s32 path, s32 heapId);
extern s32 UiTexture_GetPixelHeapId(u32);
extern s32 GraphicsHeap_AllocTailById(s32, s32);
extern const char gUiTextureLoadLocalizedPathFmt[];
extern const char gUiTextureLoadSharedPathFmt[];
UiTextureCacheEntryView *UiTexture_GetOrLoad(s32 completionTarget, s32 name, u32 storageSelector, s32 pixelStorageBytes) {
    u8 buf[0x80];
    UiTextureCacheEntryView *texture;
    UiResourceLoadRequestView *request;
    texture = UiTexture_FindByName(name);
    if (texture != 0) {
        return texture;
    }
    texture = UiTexture_ReserveCacheEntry(name);
    if (UiTexture_UsesLocalizedPath(name) != 0) {
        OS_SPrintf(buf, gUiTextureLoadLocalizedPathFmt, Language_GetResourceCode(), name);
    } else {
        OS_SPrintf(buf, gUiTextureLoadSharedPathFmt, name);
    }
    request = (UiResourceLoadRequestView *)UiResource_BeginFileLoadRequest((s32)buf, 5);
    if (request == 0) {
        return 0;
    }
    request->requestKind = 1;
    request->destinationTexture = texture;
    request->textureFlags = storageSelector;
    request->completionTarget = completionTarget;
    if (pixelStorageBytes > 0 && texture->pixelAddress == -1) {
        texture->pixelAddress = GraphicsHeap_AllocTailById(UiTexture_GetPixelHeapId(storageSelector), pixelStorageBytes);
    }
    texture->flags |= 8;
    ((UiTextureLoadRequestSlotView *)texture)->loadRequest = request;
    return texture;
}

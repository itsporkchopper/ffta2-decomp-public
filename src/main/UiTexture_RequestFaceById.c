#include "ui_texture_cache.h"
#include "types.h"
typedef struct { u8 pad[0xa]; u8 requestKind; u8 pad1; u8 textureFlags; u8 pad2[7]; UiTextureCacheEntry *destinationTexture; } UiResourceLoadRequestView;
extern struct { u32 pad[3]; void *packedIndexAddress; } gUiMenuColorCount;
extern char gFaceTextureLoadNameFmt[], gFacePakPath[];
extern void OS_SPrintf(void *buf, void *fmt, void *n);
struct UiResourceLoadRequestStorage;
extern struct UiResourceLoadRequestStorage *UiResource_BeginPackedFileLoadRequest(s32 packedIndexAddress, s32 archivePathAddress, s32 entryIndex, s32 heapId);
extern UiTextureCacheEntry *UiTexture_ReserveCacheEntry(u8 *name);
UiTextureCacheEntry *UiTexture_RequestFaceById(u32 faceTextureId, s32 flag)
{
    u8 buf[0x10];
    UiResourceLoadRequestView *request;
    UiTextureCacheEntry *texture;
    if (faceTextureId == 0) return 0;
    OS_SPrintf(buf, gFaceTextureLoadNameFmt, (void *)faceTextureId);
    request = (UiResourceLoadRequestView *)UiResource_BeginPackedFileLoadRequest(
        (s32)gUiMenuColorCount.packedIndexAddress, (s32)gFacePakPath, (s32)faceTextureId, 5);
    if (request == 0) return 0;
    texture = UiTexture_ReserveCacheEntry(buf);
    request->requestKind = 1;
    request->destinationTexture = texture;
    request->textureFlags = 3;
    texture->flags |= 0x20;
    if (flag != 0) texture->flags |= 0x100;
    texture->loadRequest = request;
    return texture;
}

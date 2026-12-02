#include "types.h"
#pragma opt_lifetimes off
typedef struct { u8 pad[0xc]; u16 flags; } UiPreloadTextureAccess;
typedef struct { u8 pad[0xa]; u8 pendingLoadCount; } UiPreloadCounterAccess;
typedef struct { u8 pad[0x10]; UiPreloadCounterAccess *loadCounter; } UiPreloadContextAccess;
extern s32 UiResource_GetTextureNameCount(u8 *);
extern s32 UiResource_GetTextureNameEntry(u8 *, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern UiPreloadTextureAccess *UiTexture_FindByName(s32);
extern s32 UiTexture_GetFileSize(s32);
extern s32 UiTexture_GetPixelHeapId(u32);
extern s32 GraphicsHeap_GetFreeSizeById(s32);
extern UiPreloadTextureAccess *UiTexture_GetOrLoad(s32, s32, u32, s32);
void UiResource_QueueTexturePreloads(u8 *resource, u8 *selectors, UiPreloadContextAccess *context) {
    s32 textureNames[20];
    s32 fileSize;
    s32 textureIndex;
    u32 selector;
    UiPreloadCounterAccess *loadCounter;
    s32 textureName;
    s32 textureCount;
    s32 i;
    UiPreloadTextureAccess *texture;
    textureCount = UiResource_GetTextureNameCount(resource);
    loadCounter = context->loadCounter;
    if (textureCount == 0) {
        return;
    }
    MI_CpuFill8(textureNames, 0, 0x50);
    i = 0;
    goto c1;
b1:
    textureNames[i] = UiResource_GetTextureNameEntry(resource, i) + 1;
    i++;
c1:
    if (i < textureCount) goto b1;
    i = 1;
    goto c2;
b2:
    selector = selectors[i];
    if (selector == 0) {
        return;
    }
    textureIndex = 0;
    goto c3;
b3:
    textureName = textureNames[textureIndex];
    if (UiTexture_FindByName(textureName) != 0) goto next;
    fileSize = UiTexture_GetFileSize(textureName);
    if (GraphicsHeap_GetFreeSizeById(UiTexture_GetPixelHeapId(selector)) < fileSize) goto next;
    texture = UiTexture_GetOrLoad(0, textureName, selector, fileSize);
    texture->flags |= 0x80;
    resource[2] = 0x80;
    if (loadCounter != 0) {
        loadCounter->pendingLoadCount++;
    }
next:
    textureIndex++;
c3:
    if (textureIndex < textureCount) goto b3;
    i++;
c2:
    if (i < 4) goto b2;
}

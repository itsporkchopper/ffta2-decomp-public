#include "types.h"
#pragma opt_loop_invariants off
typedef struct T {
    u8 pad0[0xc]; u32 fc; u8 pad1[0xc]; void *f18; u8 pad2[0x2]; u16 arr[1];
} T;
typedef struct {
    u8 pad[0x3dc0];
    void *animationEntries; void *graphicsEntries; u8 pad2[8]; void *pendingLoads; u8 pad3[8]; void *(*allocAuxiliaryBuffer)(u32);
} SpriteResourceCacheView;
typedef struct { u8 pad[0x1c]; u16 animationIds[0x20]; s16 animationCount; u8 requestFlags; } SpriteResourceLoadRequestView;
extern BOOL SpriteResource_HasAnimationLayer(void *c, u32 a, u32 b, s32 j, s32 i);
extern void *List_FindByKey(void *l, u32 k);
extern void SpriteResource_RetainAnimation(void *r, void *c, u32 a);
extern void *List_Append(void *l, void *n);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
void SpriteResource_RequestAnimation(SpriteResourceCacheView *cache, u32 resourceId, u32 animationId, s32 flag, s32 g)
{
    s32 directionBank;
    s32 layerIndex;
    s32 retainedAnyLayer;
    void *animationEntry;
    SpriteResourceLoadRequestView *request;
    s32 requestIndex;
    retainedAnyLayer = 0;
    layerIndex = 0;
    goto ocond;
obody:
    directionBank = 0;
    goto icond;
ibody:
    if (SpriteResource_HasAnimationLayer(cache, resourceId, animationId, directionBank, layerIndex)) {
        animationEntry = List_FindByKey(cache->animationEntries, layerIndex | (((directionBank & 3) << 4) | (animationId << 8)) | (resourceId << 16));
        if (animationEntry != 0) {
            SpriteResource_RetainAnimation(animationEntry, cache, resourceId);
            retainedAnyLayer = 1;
        }
    }
    directionBank++;
icond:
    if (directionBank < 2) goto ibody;
    layerIndex++;
ocond:
    if (layerIndex < 4) goto obody;
    if (retainedAnyLayer == 1) return;
    request = List_FindByKey(cache->pendingLoads, resourceId);
    if (request == 0) {
        request = cache->allocAuxiliaryBuffer(0x78);
        MI_CpuFill8(request, 0, 0x78);
        *(u32 *)((u8 *)request + 0xc) = resourceId;
        cache->pendingLoads = List_Append(cache->pendingLoads, request);
    }
    requestIndex = request->animationCount;
    request->animationCount = requestIndex + 1;
    request->animationIds[requestIndex] = animationId;
    request->requestFlags = (flag != 0);
    request->requestFlags = request->requestFlags | (u8)(g != 0 ? 2 : 0);
}

#include "types.h"
#pragma opt_lifetimes off
typedef struct { u8 opcode; u8 pad[6]; u8 graphicsId; u8 pad2[8]; } SpriteFrameCommandView;
typedef struct { s16 commandCount; s16 pad; SpriteFrameCommandView t[1]; } SpriteAnimationCommandTableView;
typedef struct SpriteResourceNodeView { struct SpriteResourceNodeView *next; u8 pad[4]; s32 refCount; u32 entryKey; void *payloadData; void *f14; struct SpriteResourceNodeView *graphicsRequests; } SpriteResourceNodeView;
#define R SpriteResourceNodeView
#define L SpriteResourceNodeView
typedef struct {
    u8 pad[8]; s32 refCount; u32 animationKey; SpriteAnimationCommandTableView *commandData; R *paletteEntry; R *frameTableEntry; u16 resourceId; u16 pad3; u32 resourceFlags;
} SpriteAnimationEntryView;
typedef struct {
    u8 pad[0x3dc0];
    void *animationEntries; void *graphicsEntries; void *frameTableEntries; void *paletteEntries; void *pendingLoads;
} SpriteResourceCacheView;
extern void Mem_Free(void *p);
extern void FileEntry_Close(void *p);
extern void *List_Remove(void *l, void *n);
extern L *List_FindByKey(void *l, u32 k);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
void SpriteResource_ReleaseAnimation(SpriteResourceCacheView *cache, SpriteAnimationEntryView *animationEntry)
{
    s32 i;
    SpriteFrameCommandView *command;
    L *resourceEntry;
    SpriteResourceNodeView *graphicsRequest;
    SpriteResourceNodeView *nextGraphicsRequest;
    u32 resourceFlags, resourceId;
    animationEntry->paletteEntry->refCount--;
    if (animationEntry->paletteEntry->refCount <= 0) {
        Mem_Free(animationEntry->paletteEntry->payloadData);
        cache->paletteEntries = List_Remove(cache->paletteEntries, animationEntry->paletteEntry);
        MI_CpuFill8(animationEntry->paletteEntry, 0, 0x18);
    }
    animationEntry->frameTableEntry->refCount--;
    if (animationEntry->frameTableEntry->refCount <= 0) {
        Mem_Free(animationEntry->frameTableEntry->payloadData);
        cache->frameTableEntries = List_Remove(cache->frameTableEntries, animationEntry->frameTableEntry);
        MI_CpuFill8(animationEntry->frameTableEntry, 0, 0x18);
    }
    i = 0;
    command = (SpriteFrameCommandView *)((u8 *)animationEntry->commandData + 4);
    goto cond;
body:
    if (command->opcode == 1) {
        u32 graphicsKey;
        resourceFlags = animationEntry->resourceFlags;
        resourceId = animationEntry->resourceId;
        if (resourceFlags & 1) {
            graphicsKey = ((volatile SpriteFrameCommandView *)command)->graphicsId | (resourceId << 16);
        } else {
            graphicsKey = ((volatile SpriteFrameCommandView *)command)->graphicsId | (resourceId << 16) | 0x80000000;
        }
        resourceEntry = List_FindByKey(cache->graphicsEntries, graphicsKey);
        if (resourceEntry == 0) {
            resourceEntry = List_FindByKey(cache->pendingLoads, animationEntry->resourceId);
            if (resourceEntry != 0) {
                graphicsRequest = resourceEntry->graphicsRequests;
                goto icond;
ibody:
                {
                    nextGraphicsRequest = graphicsRequest->next;
                    if (graphicsRequest->entryKey == command->graphicsId) {
                        graphicsRequest->refCount--;
                        if (graphicsRequest->refCount <= 0) {
                            if (graphicsRequest->payloadData != 0) Mem_Free(graphicsRequest->payloadData);
                            if (graphicsRequest->f14 != 0) FileEntry_Close(graphicsRequest->f14);
                            resourceEntry->graphicsRequests = List_Remove(resourceEntry->graphicsRequests, graphicsRequest);
                            Mem_Free(graphicsRequest);
                        }
                    }
                    graphicsRequest = nextGraphicsRequest;
                }
icond:
                if (graphicsRequest != 0) goto ibody;
            }
        } else {
            resourceEntry->refCount--;
            if (resourceEntry->refCount <= 0) {
                Mem_Free(resourceEntry->payloadData);
                cache->graphicsEntries = List_Remove(cache->graphicsEntries, resourceEntry);
                MI_CpuFill8(resourceEntry, 0, 0x18);
            }
        }
    }
    i++;
    command++;
cond:
    if (i < animationEntry->commandData->commandCount) goto body;
    animationEntry->refCount--;
    if (animationEntry->refCount > 0) return;
    Mem_Free(animationEntry->commandData);
    cache->animationEntries = List_Remove(cache->animationEntries, animationEntry);
    MI_CpuFill8(animationEntry, 0, 0x28);
}

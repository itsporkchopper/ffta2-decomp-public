#include "sprite_resource.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
typedef struct { u8 opcode; u8 pad[6]; u8 graphicsId; u8 pad2[8]; } SpriteFrameCommandView;
typedef struct { s16 commandCount; s16 pad; SpriteFrameCommandView commands[1]; } SpriteAnimationCommandTableView;
typedef struct { u16 pieceDataOffset; u16 graphicsByteCount; u32 archiveOffset; } SpriteGraphicsTableEntry;
typedef struct { u8 pad[0x10]; SpriteGraphicsTableEntry *frameTableData; } SpriteFrameTableEntryView;
typedef struct SpriteResourceNodeView {
    struct SpriteResourceNodeView *next; u8 pad[4]; s32 refCount; u32 entryKey; void *payloadData; void *f14; struct SpriteResourceNodeView *frameTableEntry;
    u16 resourceId; u8 directionBank; u8 layerIndex; u32 resourceFlags; u32 decodedByteCount;
} SpriteResourceNodeView;
typedef struct SpriteResourceLoadRequestView {
    struct SpriteResourceLoadRequestView *next; u8 pad[4]; s32 f8; u32 resourceKey; void *archiveData; void *fileEntry; SpriteResourceNodeView *graphicsRequests;
    u16 animationIds[0x20]; s16 animationCount; u8 requestFlags; u8 loadState; SpriteResourceNodeView *animationEntries; void (*completionCallback)(struct SpriteResourceLoadRequestView *, void *); void *callbackArgument;
} SpriteResourceLoadRequestView;
typedef struct {
    u8 pad[0x3dc0];
    SpriteResourceNodeView *animationEntries; SpriteResourceNodeView *graphicsEntries; SpriteResourceNodeView *frameTableEntries; SpriteResourceNodeView *paletteEntries; SpriteResourceLoadRequestView *pendingLoads; u32 animationTable; u32 (*allocPrimaryBuffer)(u32);
    void *(*allocAuxiliaryBuffer)(u32); void *(*allocReadBuffer)(u32); u32 cgArchiveIndex; u32 sstArchiveIndex;
} SpriteResourceCacheView;
static inline BOOL fl(u32 resourceKey)
{
    switch (resourceKey & 0x80000000) { default: return 1; case 0: return 0; }
}
extern u8 gUnitSstPakPath[];
extern u8 gUnitCgPakPath[];
extern s32 FileEntry_HasFreeSlot(void);
extern u32 FileEntry_OpenPacked(u32 archiveIndex, void *archivePath, u32 entryIndex, s32 queuePartition);
extern u32 FileEntry_GetSize(u32 fileEntry);
extern void FileEntry_StartRead(u32 fileEntry, void *destination, u32 byteCount);
extern void FileEntry_StartReadRange(u32 fileEntry, void *destination, u32 fileOffsetBytes, u32 byteCount);
extern s32 FileEntry_IsDone(u32 fileEntry);
extern void FileEntry_Close(u32 fileEntry);
extern void Mem_Free(void *allocation);
extern void *List_Append(void *listHead, void *node);
extern void *List_Prepend(void *listHead, void *node);
extern void *List_Remove(void *listHead, void *node);
extern SpriteResourceNodeView *List_FindByKey(void *listHead, u32 entryKey);
extern void MI_CpuFill8(void *destination, s32 fillByte, s32 byteCount);
extern void MI_UncompressLZ8(void *source, void *destination);
extern void SpriteResource_FreeGraphicsRequests(void *graphicsRequests);
extern BOOL SpriteResource_HasAnimationLayer(void *cache, u32 resourceId, u32 animationId, s32 directionBank, s32 layerIndex);
extern void SpriteResource_RetainAnimation(void *animationEntry, void *cache, u32 resourceId);
extern SpriteResourceNodeView *SpriteResource_FindFreeGraphicsEntry(void *cache);
extern SpriteResourceNodeView *SpriteResource_FindFreeFrameTableEntry(void *cache);
extern SpriteResourceNodeView *SpriteResource_FindFreeAnimationEntry(void *cache);
extern SpriteResourceNodeView *SpriteResource_FindFreePaletteEntry(void *cache);
extern s32 SpriteResource_AllocBuffer(void *cache, u32 byteCount);
extern u32 SpriteResource_DecodeArchiveEntry(void *cache, void *archiveData, u32 entryId, void *decodedDataOut, void *packedEntryOut);
#define X x
#define XR ((SpriteResourceNodeView *)x)
#define XE ((SpriteFrameCommandView *)x)
#define AN ((SpriteResourceNodeView *)again)
#define IN ((SpriteResourceNodeView *)i)
#define JE ((SpriteGraphicsTableEntry *)j)
#define IO ((SpriteResourceNodeView *)id)
void SpriteResource_UpdateLoads(SpriteResourceCacheView *cache)
{
    SpriteResourceLoadRequestView *request;
    s32 i;
    s32 j;
    u32 id;
    s32 again;
    u32 x;
    SpriteResourceLoadRequestView *nextRequest;
    SpriteResourceNodeView *animationEntry;
    SpriteResourceNodeView *cachedEntry;
    s32 commandIndex;
    u32 readBytes;
    void *decodedData;
    void *packedEntry;
    request = cache->pendingLoads;
    goto ocond;
obody:
    nextRequest = request->next;
    again = 0;
top:
    switch (request->loadState) {
    case 0:
        if (request->archiveData == 0) {
            if (FileEntry_HasFreeSlot() <= 0) return;
            request->fileEntry = FileEntry_OpenPacked(cache->sstArchiveIndex, gUnitSstPakPath, request->resourceKey, 1);
            readBytes = FileEntry_GetSize(request->fileEntry);
            request->archiveData = (void *)cache->allocReadBuffer(readBytes);
            FileEntry_StartRead(request->fileEntry, request->archiveData, readBytes);
            break;
        }
        if (request->fileEntry != 0) {
            if (FileEntry_IsDone(request->fileEntry) != 0) {
                FileEntry_Close(request->fileEntry);
                request->fileEntry = 0;
            }
            break;
        }
        if (request->animationEntries != 0) {
            cache->animationEntries = List_Append(cache->animationEntries, request->animationEntries);
            request->animationEntries = 0;
            break;
        }
        request->animationCount--;
        if (request->animationCount < 0) {
            Mem_Free(request->archiveData);
            SpriteResource_FreeGraphicsRequests(request->graphicsRequests);
            cache->pendingLoads = List_Remove(cache->pendingLoads, request);
            Mem_Free(request);
            return;
        }
        if (FileEntry_HasFreeSlot() <= 0) {
            request->animationCount++;
            return;
        }
        again = 1;
        id = request->animationIds[request->animationCount];
        i = 0;
        goto c1;
b1:
        j = 0;
        goto c2;
b2:
        X = (request->resourceKey << 16) | (i | (((j & 3) << 4) | (id << 8)));
        cachedEntry = List_FindByKey(cache->animationEntries, X);
        if (cachedEntry != 0) {
            SpriteResource_RetainAnimation(cachedEntry, cache, request->resourceKey);
            again = 0;
        }
        j++;
c2:
        if (j <= 1) goto b2;
        i++;
c1:
        if (i < 4) goto b1;
        if (again == 0) {
            again = 1;
            break;
        }
        i = 0;
        goto c3;
b3:
        j = 0;
        goto c4;
b4:
        if (SpriteResource_HasAnimationLayer(cache, request->resourceKey, id, j, i)) {
            X = i | (((j & 3) << 4) | (id << 8));
            again = SpriteResource_DecodeArchiveEntry(cache, request->archiveData, (u16)X, &decodedData, &packedEntry);
            if (again != 0) {
                animationEntry = SpriteResource_FindFreeAnimationEntry(cache);
                animationEntry->payloadData = decodedData;
                animationEntry->decodedByteCount = again;
                animationEntry->entryKey = X | (request->resourceKey << 16);
                animationEntry->resourceId = request->resourceKey;
                animationEntry->directionBank = j;
                animationEntry->layerIndex = i;
                animationEntry->refCount++;
                x = (u32)List_FindByKey(cache->paletteEntries, request->resourceKey);
                if (XR == 0) {
                    again = SpriteResource_DecodeArchiveEntry(cache, request->archiveData, 0xf0, &decodedData, &packedEntry);
                    x = (u32)SpriteResource_FindFreePaletteEntry(cache);
                    XR->payloadData = decodedData;
                    XR->f14 = (void *)again;
                    XR->entryKey = request->resourceKey;
                    cache->paletteEntries = List_Prepend(cache->paletteEntries, XR);
                }
                XR->refCount++;
                animationEntry->f14 = XR;
                x = (u32)List_FindByKey(cache->frameTableEntries, request->resourceKey);
                if (XR == 0) {
                    again = SpriteResource_DecodeArchiveEntry(cache, request->archiveData, 0xff, &decodedData, &packedEntry);
                    x = (u32)SpriteResource_FindFreeFrameTableEntry(cache);
                    XR->payloadData = decodedData;
                    XR->f14 = (void *)again;
                    XR->entryKey = request->resourceKey;
                    cache->frameTableEntries = List_Prepend(cache->frameTableEntries, XR);
                }
                XR->refCount++;
                animationEntry->frameTableEntry = XR;
                if (request->requestFlags & 1) {
                    SpriteAnimationCommandTableView *commandTable = (SpriteAnimationCommandTableView *)((SpriteResourceNodeView *)animationEntry->payloadData);
                    commandIndex = 0;
                    x = (u32)commandTable->commands;
                    goto c5;
b5:
                    if (XE->opcode == 1) {
                        cachedEntry = List_FindByKey(cache->graphicsEntries, (request->resourceKey << 16) | XE->graphicsId);
                        if (cachedEntry != 0) {
                            cachedEntry->refCount++;
                        } else {
                            again = (s32)List_FindByKey(request->graphicsRequests, XE->graphicsId);
                            if (AN == 0) {
                                again = (s32)cache->allocReadBuffer(0x18);
                                MI_CpuFill8(AN, 0, 0x18);
                                AN->entryKey = XE->graphicsId;
                                request->graphicsRequests = List_Append(request->graphicsRequests, AN);
                            }
                            AN->refCount++;
                        }
                    }
                    commandIndex++;
                    x += sizeof(SpriteFrameCommandView);
c5:
                    if (commandIndex < ((SpriteAnimationCommandTableView *)animationEntry->payloadData)->commandCount) goto b5;
                    request->loadState = 1;
                }
                if (request->requestFlags & 1) animationEntry->resourceFlags |= 1;
                request->animationEntries = List_Prepend(request->animationEntries, animationEntry);
            }
        }
        j++;
c4:
        if (j <= 1) goto b4;
        i++;
c3:
        if (i < 4) goto b3;
        return;
    case 1:
    case 2:
        if (request->graphicsRequests != 0) {
            if (FileEntry_HasFreeSlot() <= 0) break;
            i = (s32)request->graphicsRequests;
            j = (s32)((SpriteGraphicsTableEntry *)((u8 *)((SpriteFrameTableEntryView *)request->animationEntries->frameTableEntry)->frameTableData + 0) + IN->entryKey);
            if (IN->f14 == 0) {
                IN->payloadData = (void *)cache->allocReadBuffer(JE->graphicsByteCount);
                IN->f14 = (void *)FileEntry_OpenPacked(cache->cgArchiveIndex, gUnitCgPakPath, request->resourceKey & ~0x80000000, 1);
                FileEntry_StartReadRange((u32)IN->f14, IN->payloadData, JE->archiveOffset, JE->graphicsByteCount);
                break;
            }
            if (FileEntry_IsDone((u32)IN->f14) == 0) break;
            FileEntry_Close((u32)IN->f14);
            IN->f14 = 0;
            id = (u32)SpriteResource_FindFreeGraphicsEntry(cache);
            if (request->requestFlags & 2) IO->payloadData = (void *)cache->allocAuxiliaryBuffer(JE->graphicsByteCount);
            else IO->payloadData = (void *)SpriteResource_AllocBuffer(cache, JE->graphicsByteCount);
            IO->f14 = (void *)(u32)JE->graphicsByteCount;
            MI_UncompressLZ8(IN->payloadData, IO->payloadData);
            request->graphicsRequests = List_Remove(request->graphicsRequests, IN);
            if (fl(request->resourceKey)) IO->entryKey = IN->entryKey | (request->resourceKey << 16) | 0x80000000;
            else IO->entryKey = IN->entryKey | (request->resourceKey << 16);
            cache->graphicsEntries = List_Append(cache->graphicsEntries, IO);
            IO->refCount = IN->refCount;
            if (IN->payloadData != 0) Mem_Free(IN->payloadData);
            Mem_Free(IN);
        }
        if (request->graphicsRequests != 0) break;
        if (request->loadState != 2) {
            request->loadState = 0;
            return;
        }
        if (request->completionCallback != 0) request->completionCallback(request, request->callbackArgument);
        cache->pendingLoads = List_Remove(cache->pendingLoads, request);
        SpriteResource_FreeGraphicsRequests(request->graphicsRequests);
        Mem_Free(request);
        return;
    default:
        break;
    }
    if (again != 0) goto top;
    request = nextRequest;
ocond:
    if (request != 0) goto obody;
}

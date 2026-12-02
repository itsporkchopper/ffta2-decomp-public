#include "types.h"
#include "file_entry_slot.h"

typedef struct UiResourceCompletionTarget {
    u8 pad[4];
    void (*completionCallback)(struct UiResourceCompletionTarget *);
    u8 pad8[2];
    u8 pendingLoadCount;
} UiResourceCompletionTarget;

typedef struct UiResourceLoadRequestStorage {
    void *fileEntry;
    void *payload;
    u8 state;
    u8 previousState;
    u8 requestKind;
    u8 stateByte;
    u8 textureFlags;
    u8 reserved[3];
    void *completionTarget;
    void *destinationTexture;
} UiResourceLoadRequestStorage;

extern UiResourceLoadRequestStorage gUiResourceLoadRequests[0x14];

extern s32 FileEntry_LoadPackedAllocatedByMode(s32 packedIndexAddress, s32 archivePathAddress, s32 entryIndex, s32 heapId, s32 mode, s32 queuePartition);
extern s32 UiResource_LoadFileByMode(s32 path, s32 heapId, s32 mode);
extern s32 UiTexture_PollTransfers(void *texture, s32 mode);
extern u32 FileEntry_IsDone(FileEntrySlot *entry);
extern void FileEntry_Close(FileEntrySlot *slot);
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern void Mem_Free(void *address);
extern void UiResource_QueueTexturePreloads(u8 *resource, u8 *selectors, UiResourceLoadRequestStorage *context);
extern void UiResource_SetDataByteThree(void *resource, u32 value);
extern void UiTexture_PrepareDataAndQueueUploads(void *texture, void *payload, u32 textureFlags);

UiResourceLoadRequestStorage *UiResource_GetFreeLoadRequest(void) {
    UiResourceLoadRequestStorage *request = gUiResourceLoadRequests;
    s32 requestIndex = 0;
    goto cond;
body:
    if (request->state == 0) {
        MI_CpuFill8(request, 0, sizeof(*request));
        return request;
    }
    requestIndex++;
    request++;
cond:
    if (requestIndex < (s32)(sizeof(gUiResourceLoadRequests) / sizeof(gUiResourceLoadRequests[0]))) goto body;
    return 0;
}

s32 UiResource_IsRequestFileDone(UiResourceLoadRequestStorage *request) {
    if (request == 0 || request->fileEntry == 0) {
        return 1;
    }
    return FileEntry_IsDone((FileEntrySlot *)request->fileEntry);
}

void UiResource_CloseRequestFile(UiResourceLoadRequestStorage *request) {
    if (request->fileEntry == 0) {
        return;
    }
    FileEntry_Close((FileEntrySlot *)request->fileEntry);
    request->fileEntry = 0;
}

void UiResource_ReleaseLoadRequest(UiResourceLoadRequestStorage *request) {
    if (request == 0) {
        return;
    }
    UiResource_CloseRequestFile(request);
    request->destinationTexture = 0;
    request->state = 0;
    request->requestKind = 0;
    request->reserved[2] = 0;
    request->reserved[1] = 0;
    request->reserved[0] = 0;
    request->textureFlags = 0;
    request->completionTarget = 0;
}

void UiResource_FreeRequestBuffer(UiResourceLoadRequestStorage *request) {
    if (request->payload == 0) {
        return;
    }
    Mem_Free(request->payload);
    request->payload = 0;
}

void UiResource_ClearLoadRequests(void) {
    MI_CpuFill8(gUiResourceLoadRequests, 0, sizeof(gUiResourceLoadRequests));
}

void UiResource_ReleaseAllLoadRequests(void) {
    UiResourceLoadRequestStorage *request = gUiResourceLoadRequests;
    s32 requestIndex = 0;
    goto cond;
body:
    UiResource_ReleaseLoadRequest(request);
    requestIndex++;
    request++;
cond:
    if (requestIndex < (s32)(sizeof(gUiResourceLoadRequests) / sizeof(gUiResourceLoadRequests[0]))) goto body;
}

UiResourceLoadRequestStorage *UiResource_BeginFileLoadRequest(s32 path, s32 heapId) {
    FileEntrySlot *fileEntry = (FileEntrySlot *)UiResource_LoadFileByMode(path, heapId, 1);
    UiResourceLoadRequestStorage *request = UiResource_GetFreeLoadRequest();
    request->payload = (void *)fileEntry->readDestinationAddress;
    request->fileEntry = fileEntry;
    request->state = 1;
    return request;
}

UiResourceLoadRequestStorage *UiResource_BeginPackedFileLoadRequest(s32 packedIndexAddress, s32 archivePathAddress, s32 entryIndex, s32 heapId) {
    FileEntrySlot *fileEntry = (FileEntrySlot *)FileEntry_LoadPackedAllocatedByMode(packedIndexAddress, archivePathAddress, entryIndex, heapId, 1, 0);
    UiResourceLoadRequestStorage *loadRequest = UiResource_GetFreeLoadRequest();
    loadRequest->payload = (void *)fileEntry->readDestinationAddress;
    loadRequest->fileEntry = fileEntry;
    loadRequest->state = 1;
    return loadRequest;
}

void UiResource_UpdateLoadRequests(void) {
    UiResourceLoadRequestStorage *request;
    s32 requestIndex;
    UiResourceCompletionTarget *completionTarget;
    request = gUiResourceLoadRequests;
    requestIndex = 0;
    goto cond;
body:
    switch (request->state) {
    case 1:
        if (UiResource_IsRequestFileDone(request) == 0) break;
        UiResource_CloseRequestFile(request);
        switch (request->requestKind) {
        case 1:
            UiTexture_PrepareDataAndQueueUploads(request->destinationTexture, request->payload, request->textureFlags);
            request->state = 2;
            break;
        case 2:
        case 4:
            UiResource_SetDataByteThree(request->payload, (u32)request->completionTarget);
            if (request->requestKind == 4) {
                UiResource_QueueTexturePreloads(request->payload, &request->textureFlags, request);
            }
            completionTarget = (UiResourceCompletionTarget *)request->completionTarget;
            if (completionTarget != 0) {
                completionTarget->pendingLoadCount--;
                if (completionTarget->pendingLoadCount == 0 && completionTarget->completionCallback != 0) {
                    completionTarget->completionCallback(completionTarget);
                }
            }
            UiResource_ReleaseLoadRequest(request);
            break;
        }
        break;
    case 2:
        if (request->requestKind != 1 && request->requestKind != 3) break;
        if (UiTexture_PollTransfers(request->destinationTexture, 0) == 0) break;
        completionTarget = (UiResourceCompletionTarget *)request->completionTarget;
        if (completionTarget != 0) {
            completionTarget->pendingLoadCount--;
            if (completionTarget->pendingLoadCount == 0 && completionTarget->completionCallback != 0) {
                completionTarget->completionCallback(completionTarget);
            }
        }
        UiResource_FreeRequestBuffer(request);
        UiResource_ReleaseLoadRequest(request);
        break;
    case 3:
        if (request->previousState != 1 && request->previousState != 2) break;
        if (UiResource_IsRequestFileDone(request) == 0) break;
        UiResource_CloseRequestFile(request);
        UiResource_FreeRequestBuffer(request);
        UiResource_ReleaseLoadRequest(request);
        break;
    }
    requestIndex++;
    request++;
cond:
    if (requestIndex < (s32)(sizeof(gUiResourceLoadRequests) / sizeof(gUiResourceLoadRequests[0]))) goto body;
}

s32 UiResource_AreLoadsComplete(void) {
    UiResourceLoadRequestStorage *request = gUiResourceLoadRequests;
    s32 requestIndex = 0;
    goto cond;
body:
    if (request->state != 0) {
        return 0;
    }
    requestIndex++;
    request++;
cond:
    if (requestIndex < (s32)(sizeof(gUiResourceLoadRequests) / sizeof(gUiResourceLoadRequests[0]))) goto body;
    return 1;
}

typedef struct { u8 pad[0x18]; UiResourceLoadRequestStorage *loadRequest; } UiTextureRequestView;
s32 UiTexture_IsLoadRequestInactive(s32 o) {
    UiResourceLoadRequestStorage *request = gUiResourceLoadRequests;
    UiResourceLoadRequestStorage *savedRequest;
    if (o == 0) {
        return 1;
    }
    savedRequest = ((UiTextureRequestView *)o)->loadRequest;
    if (savedRequest == 0) {
        return 1;
    }
    o = 0;
    goto cond;
body:
    if (savedRequest == request) {
        if (request->state == 0) {
            return 1;
        }
        return 0;
    }
    o++;
    request++;
cond:
    if (o < (s32)(sizeof(gUiResourceLoadRequests) / sizeof(gUiResourceLoadRequests[0]))) goto body;
    return 1;
}

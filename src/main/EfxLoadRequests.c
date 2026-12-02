#include "efx_load_request.h"

// linker-alias: gEfxFirstLoadRequestSize gEfxFirstLoadRequestInUse 4 .bss
// linker-alias: gEfxFirstLoadRequestBuffer gEfxFirstLoadRequestInUse 8 .bss
// linker-alias: gEfxFirstLoadRequestFileEntry gEfxFirstLoadRequestInUse 12 .bss
// linker-alias: gEfxLaterLoadRequestRecords gEfxFirstLoadRequestInUse 16 .bss
EfxLoadRequest gEfxFirstLoadRequestInUse[8];

extern void *FileEntry_Open(u32 pathAddress);
extern void FileEntry_StartRead(FileEntrySlot *entry, u32 destinationAddress, u32 byteCount);
extern u32 FileEntry_IsDone(FileEntrySlot *entry);
extern void FileEntry_Close(FileEntrySlot *entry);
extern s32 Mem_AllocSigned(s32 heapId, s32 signedSize);

s32 Efx_AcquireLoadRequest(void)
{
    s32 requestIndex = 0;
    goto cond;
body:
    if (gEfxFirstLoadRequestInUse[requestIndex].inUse == 0) {
        gEfxFirstLoadRequestInUse[requestIndex].inUse = 1;
        return requestIndex;
    }
    requestIndex++;
cond:
    if (requestIndex < 8) goto body;
    return -1;
}

#pragma opt_propagation off
typedef struct { char c[15]; } S15;
typedef struct { char a, b; } P2;
typedef struct { P2 p[10]; } S20;
extern const char gEfxEventLoadPathPrefixStorage[], gEfxEventLoadFileNameFormatStorage[], gEfxMapCommonLoadPathPrefixStorage[], gEfxMapCommonLoadFileNameFormatStorage[];
extern const char gEfxMagicLoadPathPrefixStorage[], gEfxMagicLoadFileNameFormatStorage[], gEfxTitleLoopLoadPathFormatStorage[], gEfxTitleLoopLoadFileNameFormatStorage[];
extern void sprintf(char *d, const char *f, u32 a);
extern void strcat(char *dst, const char *src);
extern u32 Language_GetResourceCode(void);
extern void OS_SPrintf(char *d, const char *f, u32 a);
BOOL Efx_StartLoadRequest(u32 resourceKind, u32 resourceId, u32 sizeBytes, u32 requestIndex)
{
    char path[256];
    char pathSuffix[256];
    EfxLoadRequest *request = &gEfxFirstLoadRequestInUse[requestIndex];
    request->sizeBytes = sizeBytes;
    request->buffer = (u8 *)Mem_AllocSigned(5, (s32)sizeBytes);
    switch (resourceKind) {
    case 1:
        *(S15 *)path = *(S15 *)gEfxEventLoadPathPrefixStorage;
        sprintf(pathSuffix, gEfxEventLoadFileNameFormatStorage, resourceId);
        strcat(path, pathSuffix);
        break;
    case 2:
        { S20 *q = (S20 *)path; *q = *(S20 *)gEfxMapCommonLoadPathPrefixStorage; }
        sprintf(pathSuffix, gEfxMapCommonLoadFileNameFormatStorage, resourceId);
        strcat(path, pathSuffix);
        break;
    case 3:
    case 5:
        *(S15 *)path = *(S15 *)gEfxMagicLoadPathPrefixStorage;
        sprintf(pathSuffix, gEfxMagicLoadFileNameFormatStorage, resourceId);
        strcat(path, pathSuffix);
        break;
    case 8:
        OS_SPrintf(path, gEfxTitleLoopLoadPathFormatStorage, Language_GetResourceCode());
        sprintf(pathSuffix, gEfxTitleLoopLoadFileNameFormatStorage, resourceId);
        strcat(path, pathSuffix);
        break;
    case 0: case 4: case 6: case 7:
        break;
    }
    request->fileEntry = FileEntry_Open((u32)path);
    FileEntry_StartRead(request->fileEntry, (u32)request->buffer, request->sizeBytes);
    return 1;
}
#pragma opt_propagation reset

s32 Efx_PollLoadRequest(u32 requestIndex)
{
    s32 status = FileEntry_IsDone(gEfxFirstLoadRequestInUse[requestIndex].fileEntry);
    if (status != 0) {
        FileEntry_Close(gEfxFirstLoadRequestInUse[requestIndex].fileEntry);
        gEfxFirstLoadRequestInUse[requestIndex].fileEntry = 0;
    }
    return status;
}

u8 *Efx_GetLoadBuffer(u32 requestIndex)
{
    return gEfxFirstLoadRequestInUse[requestIndex].buffer;
}

void Efx_ResetLoadRequest(u32 requestIndex)
{
    EfxLoadRequest_Reset(&gEfxFirstLoadRequestInUse[requestIndex]);
}

void Efx_CancelLoadRequest(u32 requestIndex)
{
    if (gEfxFirstLoadRequestInUse[requestIndex].fileEntry != 0) {
        FileEntry_Close(gEfxFirstLoadRequestInUse[requestIndex].fileEntry);
    }
    EfxLoadRequest_Reset(&gEfxFirstLoadRequestInUse[requestIndex]);
}

BOOL Efx_IsLoadRequestFree(u32 requestIndex)
{
    return gEfxFirstLoadRequestInUse[requestIndex].inUse == 0;
}

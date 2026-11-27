#include "types.h"
#pragma opt_propagation off
typedef struct { u32 used, sizeBytes, buffer, fileEntry; } E;
typedef struct { char c[15]; } S15;
typedef struct { char a, b; } P2;
typedef struct { P2 p[10]; } S20;
extern E gEfxFirstLoadRequestInUse[];
extern const char gEfxEventLoadPathPrefixStorage[], gEfxEventLoadFileNameFormatStorage[], gEfxMapCommonLoadPathPrefixStorage[], gEfxMapCommonLoadFileNameFormatStorage[];
extern const char gEfxMagicLoadPathPrefixStorage[], gEfxMagicLoadFileNameFormatStorage[], gEfxTitleLoopLoadPathFormatStorage[], gEfxTitleLoopLoadFileNameFormatStorage[];
extern void sprintf(char *d, const char *f, u32 a);
extern void strcat(char *d, const char *s);
extern u32 Language_GetResourceCode(void);
extern void OS_SPrintf(char *d, const char *f, u32 a);
extern u32 FileEntry_Open(char *s);
extern void FileEntry_StartRead(u32 a, u32 b, u32 c);
extern u32 Mem_AllocSigned(u32 a, u32 b);
BOOL Efx_StartLoadRequest(u32 resourceKind, u32 resourceId, u32 sizeBytes, u32 requestIndex)
{
    char path[256];
    char pathSuffix[256];
    E *request = &gEfxFirstLoadRequestInUse[requestIndex];
    request->sizeBytes = sizeBytes;
    request->buffer = Mem_AllocSigned(5, sizeBytes);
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
    request->fileEntry = FileEntry_Open(path);
    FileEntry_StartRead(request->fileEntry, request->buffer, request->sizeBytes);
    return 1;
}

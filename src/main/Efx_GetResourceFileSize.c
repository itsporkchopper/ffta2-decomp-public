#include "types.h"
#pragma opt_propagation off
typedef struct { char a, b; } P2;
typedef struct { P2 p[12]; } S24;
typedef struct { char c[15]; } S15;
typedef struct { P2 p[10]; } S20;
typedef struct { P2 p[15]; } S30;
extern const char gEfxCommonAllResourceFilePath[], gEfxEventResourcePathPrefix[], gEfxEventResourceFilenameFormat[], gEfxMapCommonResourcePathPrefix[], gEfxMapCommonResourceFilenameFormat[];
extern const char gEfxMagicResourcePathPrefix[], gEfxMagicResourceFilenameFormat[], gEfxWorldMapCommonResourcePathFormat[], gEfxAuctionCommonResourcePathFormat[], gEfxTitleCommonResourceFilePath[];
extern const char gEfxLocalizedTitleLoopDirectoryFormat[], gEfxTitleLoopSizeQueryFileNameFormatStorage[];
extern void sprintf(char *buf, const char *fmt, u32 a);
extern void strcat(char *dst, const char *src);
extern u32 Language_GetResourceCode(void);
extern void OS_SPrintf(char *buf, const char *fmt, u32 a);
extern u32 FileEntry_Open(char *pathAddress);
extern u32 FileEntry_GetSize(u32 entry);
extern void FileEntry_Close(u32 slot);
u32 Efx_GetResourceFileSize(u32 resourceKind, u32 resourceId)
{
    char path[256];
    char pathSuffix[256];
    u32 fileEntry, sizeBytes;
    switch (resourceKind) {
    case 0:
        { S24 *dst = (S24 *)path; const S24 *src = (const S24 *)gEfxCommonAllResourceFilePath; *dst = *src; }
        break;
    case 1:
        *(S15 *)path = *(S15 *)gEfxEventResourcePathPrefix;
        sprintf(pathSuffix, gEfxEventResourceFilenameFormat, resourceId);
        strcat(path, pathSuffix);
        break;
    case 2:
        { S20 *dst = (S20 *)path; const S20 *src = (const S20 *)gEfxMapCommonResourcePathPrefix; *dst = *src; }
        sprintf(pathSuffix, gEfxMapCommonResourceFilenameFormat, resourceId);
        strcat(path, pathSuffix);
        break;
    case 3:
    case 5:
        *(S15 *)path = *(S15 *)gEfxMagicResourcePathPrefix;
        sprintf(pathSuffix, gEfxMagicResourceFilenameFormat, resourceId);
        strcat(path, pathSuffix);
        break;
    case 4:
        OS_SPrintf(path, gEfxWorldMapCommonResourcePathFormat, Language_GetResourceCode());
        break;
    case 6:
        OS_SPrintf(path, gEfxAuctionCommonResourcePathFormat, Language_GetResourceCode());
        break;
    case 7:
        { S30 *dst = (S30 *)path; const S30 *src = (const S30 *)gEfxTitleCommonResourceFilePath; *dst = *src; }
        break;
    case 8:
        OS_SPrintf(path, gEfxLocalizedTitleLoopDirectoryFormat, Language_GetResourceCode());
        sprintf(pathSuffix, gEfxTitleLoopSizeQueryFileNameFormatStorage, resourceId);
        strcat(path, pathSuffix);
        break;
    }
    fileEntry = FileEntry_Open(path);
    sizeBytes = FileEntry_GetSize(fileEntry);
    FileEntry_Close(fileEntry);
    return sizeBytes;
}

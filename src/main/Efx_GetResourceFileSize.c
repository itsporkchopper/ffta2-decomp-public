#include "types.h"
#pragma opt_propagation off
typedef struct { char a, b; } P2;
typedef struct { P2 p[12]; } S24;
typedef struct { char c[15]; } S15;
typedef struct { P2 p[10]; } S20;
typedef struct { P2 p[15]; } S30;
extern const char gEfxCommonAllResourceFilePath[], data_0211c158[], data_0211c168[], data_0211c174[], data_0211c188[];
extern const char data_0211c194[], data_0211c1a4[], data_0211c1b0[], data_0211c1d4[], data_0211c1f8[];
extern const char data_0211c218[], data_0211c230[];
extern void sprintf(char *d, const char *f, u32 a);
extern void strcat(char *d, const char *s);
extern u32 Language_GetResourceCode(void);
extern void OS_SPrintf(char *d, const char *f, u32 a);
extern u32 FileEntry_Open(char *s);
extern u32 FileEntry_GetSize(u32 a);
extern void FileEntry_Close(u32 a);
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
        *(S15 *)path = *(S15 *)data_0211c158;
        sprintf(pathSuffix, data_0211c168, resourceId);
        strcat(path, pathSuffix);
        break;
    case 2:
        { S20 *dst = (S20 *)path; const S20 *src = (const S20 *)data_0211c174; *dst = *src; }
        sprintf(pathSuffix, data_0211c188, resourceId);
        strcat(path, pathSuffix);
        break;
    case 3:
    case 5:
        *(S15 *)path = *(S15 *)data_0211c194;
        sprintf(pathSuffix, data_0211c1a4, resourceId);
        strcat(path, pathSuffix);
        break;
    case 4:
        OS_SPrintf(path, data_0211c1b0, Language_GetResourceCode());
        break;
    case 6:
        OS_SPrintf(path, data_0211c1d4, Language_GetResourceCode());
        break;
    case 7:
        { S30 *dst = (S30 *)path; const S30 *src = (const S30 *)data_0211c1f8; *dst = *src; }
        break;
    case 8:
        OS_SPrintf(path, data_0211c218, Language_GetResourceCode());
        sprintf(pathSuffix, data_0211c230, resourceId);
        strcat(path, pathSuffix);
        break;
    }
    fileEntry = FileEntry_Open(path);
    sizeBytes = FileEntry_GetSize(fileEntry);
    FileEntry_Close(fileEntry);
    return sizeBytes;
}

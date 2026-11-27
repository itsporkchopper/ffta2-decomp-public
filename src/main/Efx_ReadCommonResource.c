#include "types.h"
extern const char gEfxCommonResourceReadFilePathStorage[], gEfxWorldMapCommonResourceReadPathFormatStorage[], gEfxAuctionCommonResourceReadPathFormatStorage[], gEfxTitleCommonResourceReadFilePathStorage[];
extern void OS_SPrintf(char *d, const char *f, u32 a);
extern u32 Language_GetResourceCode(void);
extern u32 FileEntry_Open(const char *s);
extern void FileEntry_ReadBlocking(u32 a, u32 b, u32 c);
extern void FileEntry_Close(u32 a);
void Efx_ReadCommonResource(u32 resourceKind, u32 x, u32 sizeBytes, u32 buffer)
{
    char path[64];
    u32 fileEntry;
    switch (resourceKind) {
    case 0:
        fileEntry = FileEntry_Open(gEfxCommonResourceReadFilePathStorage);
        break;
    case 4:
        OS_SPrintf(path, gEfxWorldMapCommonResourceReadPathFormatStorage, Language_GetResourceCode());
        fileEntry = FileEntry_Open(path);
        break;
    case 6:
        OS_SPrintf(path, gEfxAuctionCommonResourceReadPathFormatStorage, Language_GetResourceCode());
        fileEntry = FileEntry_Open(path);
        break;
    case 8:
        break;
    case 7:
        fileEntry = FileEntry_Open(gEfxTitleCommonResourceReadFilePathStorage);
        break;
    }
    FileEntry_ReadBlocking(fileEntry, buffer, sizeBytes);
    FileEntry_Close(fileEntry);
}

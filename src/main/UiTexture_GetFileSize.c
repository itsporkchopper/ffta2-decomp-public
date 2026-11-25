#include "types.h"
extern void MI_CpuFill8(void *, s32, s32);
extern s32 UiTexture_UsesLocalizedPath(s32);
extern s32 Language_GetResourceCode(void);
extern void OS_SPrintf(void *, const char *, ...);
extern s32 FileEntry_Open(void *);
extern s32 FileEntry_GetSize(s32);
extern void FileEntry_Close(s32);
extern const char gUiTextureSizeLocalizedPathFmt[];
extern const char gUiTextureSizeSharedPathFmt[];
s32 UiTexture_GetFileSize(s32 textureName) {
    u8 path[0x80];
    s32 fileEntry, fileSize;
    MI_CpuFill8(path, 0, 0x80);
    if (UiTexture_UsesLocalizedPath(textureName) != 0) {
        OS_SPrintf(path, gUiTextureSizeLocalizedPathFmt, Language_GetResourceCode(), textureName);
    } else {
        OS_SPrintf(path, gUiTextureSizeSharedPathFmt, textureName);
    }
    fileEntry = FileEntry_Open(path);
    fileSize = FileEntry_GetSize(fileEntry);
    FileEntry_Close(fileEntry);
    return fileSize;
}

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
s32 UiTexture_GetFileSize(s32 k) {
    u8 buf[0x80];
    s32 a, b;
    MI_CpuFill8(buf, 0, 0x80);
    if (UiTexture_UsesLocalizedPath(k) != 0) {
        OS_SPrintf(buf, gUiTextureSizeLocalizedPathFmt, Language_GetResourceCode(), k);
    } else {
        OS_SPrintf(buf, gUiTextureSizeSharedPathFmt, k);
    }
    a = FileEntry_Open(buf);
    b = FileEntry_GetSize(a);
    FileEntry_Close(a);
    return b;
}

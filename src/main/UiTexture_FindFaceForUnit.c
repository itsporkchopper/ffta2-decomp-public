#include "types.h"
#include "ui_texture_cache.h"
extern char gFaceTextureFindNameFmt[];
extern void OS_SPrintf(void *buf, void *fmt, u32 n);
extern u32 Unit_GetFaceTextureId(u32 unitAddress);
extern UiTextureCacheEntry *UiTexture_FindByName(void *k);
UiTextureCacheEntry *UiTexture_FindFaceForUnit(u32 unitAddress)
{
    u8 buf[0x10];
    u32 faceTextureId = Unit_GetFaceTextureId(unitAddress);
    OS_SPrintf(buf, gFaceTextureFindNameFmt, faceTextureId);
    return UiTexture_FindByName(buf);
}

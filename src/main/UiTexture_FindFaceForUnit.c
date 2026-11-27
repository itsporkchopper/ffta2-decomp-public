#include "types.h"
extern char gFaceTextureFindNameFmt[];
extern void OS_SPrintf(void *buf, void *fmt, u32 n);
extern u32 Unit_GetFaceTextureId(u32 p);
extern void UiTexture_FindByName(void *p);
void UiTexture_FindFaceForUnit(u32 p)
{
    u8 buf[0x10];
    u32 r = Unit_GetFaceTextureId(p);
    OS_SPrintf(buf, gFaceTextureFindNameFmt, r);
    UiTexture_FindByName(buf);
}

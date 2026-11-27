#include "types.h"
extern char gFaceTextureFindNameFmt[];
extern void OS_SPrintf(void *buf, void *fmt, u32 n);
extern u32 func_020a48b0(u32 p);
extern void UiTexture_FindByName(void *p);
void UiTexture_FindFaceForUnit(u32 p)
{
    u8 buf[0x10];
    u32 r = func_020a48b0(p);
    OS_SPrintf(buf, gFaceTextureFindNameFmt, r);
    UiTexture_FindByName(buf);
}

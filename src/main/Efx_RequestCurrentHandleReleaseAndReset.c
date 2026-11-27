#include "types.h"

extern struct {
    u8 pad[0x14];
    u32 w14;
    u8 b18;
    u8 b19;
} gEfxPoolSharedMagicResourceHandle;
extern u8 gEfxFirstAttachmentTileKey[];
extern s32 Efx_GetHandleStatus(u32);
extern void Efx_RequestHandleRelease(u32);
extern void MI_CpuFill8(void *, u32, u32);
extern void Map_ResumeAllTextureAnimations(void);

u32 Efx_RequestCurrentHandleReleaseAndReset(void)
{
    if (gEfxPoolSharedMagicResourceHandle.w14 == 0) {
        return 1;
    }
    if (Efx_GetHandleStatus(gEfxPoolSharedMagicResourceHandle.w14) != 0) {
        Efx_RequestHandleRelease(gEfxPoolSharedMagicResourceHandle.w14);
    }
    gEfxPoolSharedMagicResourceHandle.w14 = 0;
    gEfxPoolSharedMagicResourceHandle.b18 = 0;
    gEfxPoolSharedMagicResourceHandle.b19 = 0;
    MI_CpuFill8(gEfxFirstAttachmentTileKey, 0, 0x18);
    Map_ResumeAllTextureAnimations();
    return 1;
}

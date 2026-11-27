#include "types.h"

extern struct {
    u8 pad[0x14];
    u32 w14;
    u8 b18;
    u8 b19;
} gEfxPoolSharedMagicResourceHandle;
extern struct {
    u8 pad[0x80];
    u32 w80;
} gEfxPoolResourceHeapOverrideIds;
extern u8 gEfxFirstAttachmentTileKey[];
extern u32 Efx_ReserveTrackedInstanceSlot(u32);
extern u32 EfxPool_CreateLoadRequest(u32, u16, u32);
extern void MI_CpuFill8(void *, u32, u32);

u32 Efx_BeginCurrentResourceLoad(u32 kind, u16 a1, u32 a2)
{
    if (gEfxPoolSharedMagicResourceHandle.w14 != 0) {
        return 0;
    }
    switch (kind) {
    case 0:
        gEfxPoolResourceHeapOverrideIds.w80 = 0;
        return Efx_ReserveTrackedInstanceSlot(a1);
    case 1:
    case 3:
        gEfxPoolSharedMagicResourceHandle.w14 = EfxPool_CreateLoadRequest(kind, a1, a2);
        break;
    default:
        return 0;
    }
    gEfxPoolSharedMagicResourceHandle.b18 = 0;
    gEfxPoolResourceHeapOverrideIds.w80 = kind;
    gEfxPoolSharedMagicResourceHandle.b19 = 0;
    MI_CpuFill8(gEfxFirstAttachmentTileKey, 0, 0x18);
    return 1;
}

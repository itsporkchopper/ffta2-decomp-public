#include "types.h"

extern struct {
    u8 pad[0x14];
    u32 currentResourceHandle;
    u8 skipCompletionWait;
    u8 currentSequenceSelector;
} gEfxPoolSharedMagicResourceHandle;
extern struct {
    u8 pad[0x80];
    u32 currentResourceKind;
} gEfxPoolResourceHeapOverrideIds;
extern u8 gEfxFirstAttachmentTileKey[];
extern u32 Efx_ReserveTrackedInstanceSlot(u32);
extern u32 EfxPool_CreateLoadRequest(u32, u16, u32);
extern void MI_CpuFill8(void *, u32, u32);

u32 Efx_BeginCurrentResourceLoad(u32 kind, u16 a1, u32 sequenceResourceIndex)
{
    if (gEfxPoolSharedMagicResourceHandle.currentResourceHandle != 0) {
        return 0;
    }
    switch (kind) {
    case 0:
        gEfxPoolResourceHeapOverrideIds.currentResourceKind = 0;
        return Efx_ReserveTrackedInstanceSlot(a1);
    case 1:
    case 3:
        gEfxPoolSharedMagicResourceHandle.currentResourceHandle = EfxPool_CreateLoadRequest(kind, a1, sequenceResourceIndex);
        break;
    default:
        return 0;
    }
    gEfxPoolSharedMagicResourceHandle.skipCompletionWait = 0;
    gEfxPoolResourceHeapOverrideIds.currentResourceKind = kind;
    gEfxPoolSharedMagicResourceHandle.currentSequenceSelector = 0;
    MI_CpuFill8(gEfxFirstAttachmentTileKey, 0, 0x18);
    return 1;
}

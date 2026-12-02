#include "gx_vram_load_state.h"

extern s32 GXi_DmaId;
extern void MI_DmaCopy32Async(s32, u32, u32, u32, u32, u32);
extern void MIi_CpuCopy32(u32, u32, u32);

void GX_LoadClearImageDepth(u32 source, u32 byteCount)
{
    u32 clearImageBase = gGxTextureLoadState.clearImageBase;
    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, source, clearImageBase + 0x20000, byteCount, 0, 0);
    } else {
        MIi_CpuCopy32(source, clearImageBase + 0x20000, byteCount);
    }
}

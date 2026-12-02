#include "gx_vram_load_state.h"
extern s32 GXi_DmaId;
extern void MI_DmaCopy32Async(s32 h, u32 a, u32 b, u32 size, u32 d, u32 arg);
extern void MIi_CpuCopy32(u32 a, u32 b, u32 c);
void GX_LoadTexPltt(u32 source, u32 offset, u32 byteCount)
{
    u32 texturePaletteBase = gGxTextureLoadState.texturePaletteBase;
    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, source, texturePaletteBase + offset, byteCount, 0, 0);
        return;
    }
    MIi_CpuCopy32(source, texturePaletteBase + offset, byteCount);
}

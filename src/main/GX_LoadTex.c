#include "gx_vram_load_state.h"
extern s32 GXi_DmaId;
extern void MI_DmaCopy32(s32 h, u32 a, u32 b, u32 size);
extern void MI_DmaCopy32Async(s32 h, u32 a, u32 b, u32 size, u32 d, u32 arg);
extern void MIi_CpuCopy32(u32 a, u32 b, u32 c);
void GX_LoadTex(u32 source, u32 offset, u32 byteCount)
{
    u32 secondBankBase = gGxTextureLoadState.secondBankBase;
    u32 destination;
    if (secondBankBase == 0) {
        destination = gGxTextureLoadState.firstBankBase + offset;
    } else {
        u32 firstBlockByteCount = gGxTextureLoadState.firstBlockByteCount;
        if (offset + byteCount < firstBlockByteCount) {
            destination = gGxTextureLoadState.firstBankBase + offset;
        } else if (offset >= firstBlockByteCount) {
            destination = secondBankBase + offset - firstBlockByteCount;
        } else {
            u32 firstChunkByteCount = firstBlockByteCount - offset;
            u32 firstBankBase = gGxTextureLoadState.firstBankBase;
            if (GXi_DmaId != -1 && firstChunkByteCount > 0x30) {
                MI_DmaCopy32(GXi_DmaId, source, firstBankBase + offset, firstChunkByteCount);
            } else {
                MIi_CpuCopy32(source, firstBankBase + offset, firstChunkByteCount);
            }
            if (GXi_DmaId != -1) {
                MI_DmaCopy32Async(GXi_DmaId, source + firstChunkByteCount, secondBankBase, byteCount - firstChunkByteCount, 0, 0);
                return;
            }
            MIi_CpuCopy32(source + firstChunkByteCount, secondBankBase, byteCount - firstChunkByteCount);
            return;
        }
    }
    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, source, destination, byteCount, 0, 0);
        return;
    }
    MIi_CpuCopy32(source, destination, byteCount);
}

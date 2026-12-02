#include "types.h"
extern u32 G2_GetBG3ScrPtr(void);
extern void GX_LoadBG3Scr(u32 source, u32 b, u32 c);
extern void MI_DmaFill16(u32 dmaNo, u32 destination, u32 data, u32 size);
extern void MIi_CpuClear16(u32 a, u32 b, u32 c);
extern s32 GXi_DmaId;
void GraphicsTransfer_LoadOrClearMainBg3Tilemap(s32 source, u32 offset, u32 byteCount)
{
    if (source == 0) {
        u32 bg3ScreenBase = G2_GetBG3ScrPtr();
        if (GXi_DmaId != -1 && byteCount > 0x1c) {
            MI_DmaFill16(GXi_DmaId, bg3ScreenBase + offset, 0, byteCount);
        } else {
            MIi_CpuClear16(0, bg3ScreenBase + offset, byteCount);
        }
    } else {
        GX_LoadBG3Scr(source, offset, byteCount);
    }
}

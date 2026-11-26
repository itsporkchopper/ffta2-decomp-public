#include "types.h"
extern u32 G2_GetBG3ScrPtr(void);
extern void GX_LoadBG3Scr(u32 a, u32 b, u32 c);
extern void MI_DmaFill16(u32 a, u32 b, u32 c, u32 d);
extern void MIi_CpuClear16(u32 a, u32 b, u32 c);
extern s32 GXi_DmaId;
void GraphicsTransfer_LoadOrClearMainBg3Tilemap(s32 a, u32 b, u32 c)
{
    if (a == 0) {
        u32 r = G2_GetBG3ScrPtr();
        if (GXi_DmaId != -1 && c > 0x1c) {
            MI_DmaFill16(GXi_DmaId, r + b, 0, c);
        } else {
            MIi_CpuClear16(0, r + b, c);
        }
    } else {
        GX_LoadBG3Scr(a, b, c);
    }
}

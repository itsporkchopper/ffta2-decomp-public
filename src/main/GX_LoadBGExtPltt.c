#include "types.h"
typedef struct G { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; } G;
extern G gGxExtendedPaletteLoadState;
extern s32 GXi_DmaId;
extern void MI_DmaCopy32Async(s32 h, u32 a, u32 b, u32 c, u32 d, u32 e);
extern void MIi_CpuCopy32(u32 a, u32 b, u32 c);
void GX_LoadBGExtPltt(u32 a, u32 b, u32 c)
{
    u32 d = gGxExtendedPaletteLoadState.f10 + b - gGxExtendedPaletteLoadState.fc;
    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, a, d, c, 0, 0);
        return;
    }
    MIi_CpuCopy32(a, d, c);
}

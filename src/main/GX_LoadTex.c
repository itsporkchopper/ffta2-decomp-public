#include "types.h"
typedef struct G { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; } G;
extern G gGxTextureLoadState;
extern s32 GXi_DmaId;
extern void MI_DmaCopy32(s32 h, u32 a, u32 b, u32 c);
extern void MI_DmaCopy32Async(s32 h, u32 a, u32 b, u32 c, u32 d, u32 e);
extern void MIi_CpuCopy32(u32 a, u32 b, u32 c);
void GX_LoadTex(u32 a, u32 b, u32 c)
{
    u32 r4 = gGxTextureLoadState.f18;
    u32 d;
    if (r4 == 0) {
        d = gGxTextureLoadState.f4 + b;
    } else {
        u32 lim = gGxTextureLoadState.f1c;
        if (b + c < lim) {
            d = gGxTextureLoadState.f4 + b;
        } else if (b >= lim) {
            d = r4 + b - lim;
        } else {
            u32 n = lim - b;
            u32 base = gGxTextureLoadState.f4;
            if (GXi_DmaId != -1 && n > 0x30) {
                MI_DmaCopy32(GXi_DmaId, a, base + b, n);
            } else {
                MIi_CpuCopy32(a, base + b, n);
            }
            if (GXi_DmaId != -1) {
                MI_DmaCopy32Async(GXi_DmaId, a + n, r4, c - n, 0, 0);
                return;
            }
            MIi_CpuCopy32(a + n, r4, c - n);
            return;
        }
    }
    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, a, d, c, 0, 0);
        return;
    }
    MIi_CpuCopy32(a, d, c);
}

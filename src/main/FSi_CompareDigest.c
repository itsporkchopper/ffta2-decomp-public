#include "types.h"

typedef struct { u8 *p; u32 n; } K;

extern K gFsOverlayDigestKeyState;
extern void MI_CpuFill8(void *, u32, u32);
extern void MI_CpuCopy8(u8 *, void *, u32);
extern void DGT_Hash2CalcHmac(void *, u32, u32, void *, u32);

BOOL FSi_CompareDigest(u8 *a, u32 b, u32 c)
{
    u32 h[5];
    u8 buf[0x40];
    u32 i;
    u32 *p;

    MI_CpuFill8(h, 0, 0x14);
    MI_CpuCopy8(gFsOverlayDigestKeyState.p, buf, gFsOverlayDigestKeyState.n);
    DGT_Hash2CalcHmac(h, b, c, buf, gFsOverlayDigestKeyState.n);
    p = h;
    i = 0;
    do {
        if (*p != *(u32 *)(a + i)) {
            break;
        }
        i += 4;
        p++;
    } while (i < 0x14);
    return i == 0x14;
}

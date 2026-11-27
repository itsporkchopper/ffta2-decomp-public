#include "types.h"

typedef struct { u32 f0; s32 f4; u32 f8; u32 fc; u32 f10; u32 f14; s32 f18; } G;
typedef struct { u8 pad[0x48]; u8 f48; u8 f49; } H;
typedef struct { u32 d; u8 pad[8]; u16 c; } Sub;
extern G gDualScreen3D;
extern H gDualScreen3DRenderState;
extern s32 Graphics_GetBufferSwapPending(void);
extern void Graphics_SetBufferSwapPending(s32);
extern void OS_SpinWait(s32);
extern void GX_SetBankForSubBG(s32);
extern void GX_SetBankForSubOBJ(s32);
extern void GXS_SetGraphicsMode(s32);
extern void GX_SetGraphicsMode(s32, s32, s32);
extern void GX_SetBankForLCDC(s32);
extern s32 DualScreen3D_IsEffectActive(void);
extern s32 Graphics_IsScreenFadeComplete(s32);
extern void Graphics_ConfigureDualScreenHBlankLayerSplit(s32, s32, s32);

void DualScreen3D_SwapOnVBlank(void)
{
    s32 vc;
    if (gDualScreen3D.f18 == 0) return;
    vc = *(vu16 *)0x4000006;
    if (vc <= 0xc1) OS_SpinWait(0x310);
    if ((*(vu32 *)0x4000600 & 0x8000000) != 0) return;
    if (Graphics_GetBufferSwapPending() == 0) return;
    Graphics_SetBufferSwapPending(0);
    if (gDualScreen3D.f4 != 0 && (gDualScreen3D.f14 & 1) == 0) {
        *(vu16 *)0x4000304 |= 0x8000;
        GX_SetBankForSubBG(4);
        GXS_SetGraphicsMode(5);
        {
            Sub *s = (Sub *)0x4001000;
            s->d = (s->d & ~0x1f00) | 0x400;
            s->c = (s->c & 0x43) | 0x84 | 0x4000;
        }
        if (DualScreen3D_IsEffectActive() != 0 && Graphics_IsScreenFadeComplete(3) != 0) {
            GX_SetGraphicsMode(0xe, 5, 1);
        } else {
            GX_SetGraphicsMode(1, 5, 1);
        }
        GX_SetBankForLCDC(8);
        *(vu32 *)0x4000064 = gDualScreen3DRenderState.f48 | (0xc0330000 | (gDualScreen3DRenderState.f49 << 8));
    } else if (gDualScreen3D.f4 != 0) {
        *(vu16 *)0x4000304 &= ~0x8000;
        GX_SetBankForSubOBJ(8);
        GXS_SetGraphicsMode(5);
        {
            Sub *s = (Sub *)0x4001000;
            s->d = (s->d & ~0x1f00) | 0x1000;
        }
        if (DualScreen3D_IsEffectActive() != 0 && Graphics_IsScreenFadeComplete(3) != 0) {
            GX_SetGraphicsMode(0xa, 5, 1);
        } else {
            GX_SetGraphicsMode(1, 5, 1);
        }
        GX_SetBankForLCDC(4);
        *(vu32 *)0x4000064 = gDualScreen3DRenderState.f48 | (0xc0320000 | (gDualScreen3DRenderState.f49 << 8));
    }
    gDualScreen3D.f14++;
    switch (gDualScreen3D.f10) {
    case 0: Graphics_ConfigureDualScreenHBlankLayerSplit(0, 0, 0); return;
    case 1: Graphics_ConfigureDualScreenHBlankLayerSplit(1, 0, 1); return;
    case 2: Graphics_ConfigureDualScreenHBlankLayerSplit(1, 0, 0); return;
    case 3: Graphics_ConfigureDualScreenHBlankLayerSplit(1, 1, 1); return;
    case 4: Graphics_ConfigureDualScreenHBlankLayerSplit(1, 1, 0); return;
    }
}

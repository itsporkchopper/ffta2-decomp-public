#include "types.h"
typedef struct { u32 f0, f4; u8 *p; s32 fc, f10, f14; u32 f18; s32 f1c; } G;
extern G gGraphicsHBlankEffectState;
extern const s16 gFxSinCosFirstQuadrantView[];
extern u8 gOsIrqHandlerTable[];
extern s32 DualScreen3D_GetSwapParity(void);
extern void G3X_SetHOffset(u32 a);
extern u32 Graphics_GetBg3AffineXOffset(void);
#define FXC(x) ((s32)((x) > 0.0f ? (0.5f + 4096.0f * (x)) : (4096.0f * (x) - 0.5f)))
#define SETD(v) *(vu32 *)0x4000000 = (*(vu32 *)0x4000000 & ~0x1f00) | (v)
#pragma opt_propagation off
#pragma opt_common_subs off
void Graphics_HandleHBlankEffects(void)
{
    u32 vc;
    u8 *p;
    vc = *(vu16 *)0x4000006;
    gGraphicsHBlankEffectState.f1c = gGraphicsHBlankEffectState.f1c + gGraphicsHBlankEffectState.fc;
    p = gGraphicsHBlankEffectState.p;
    if (p != 0 && (s32)vc < 0xc0) {
        s32 fx = FXC(100.0f * (float)(s32)vc);
        s32 m = (s32)(((s64)gGraphicsHBlankEffectState.f10 * fx + 0x800) >> 12);
        s32 ang = (u16)((m >> 12) + (gGraphicsHBlankEffectState.f1c >> 12));
        s32 sn = gFxSinCosFirstQuadrantView[(ang >> 4) * 2];
        s32 r = (s32)((float)(gGraphicsHBlankEffectState.f14 >> 12) * ((float)sn / 4096.0f));
        if (*(u32 *)(p + 0x80) != 0) G3X_SetHOffset(r);
        if (*(u32 *)(gGraphicsHBlankEffectState.p + 0x84) != 0) *(vu32 *)0x4000014 = r & 0x1ff;
        if (*(u32 *)(gGraphicsHBlankEffectState.p + 0x88) != 0) *(vu32 *)0x4000018 = r & 0x1ff;
        if (*(u32 *)(gGraphicsHBlankEffectState.p + 0x8c) != 0) *(vu32 *)0x4000038 = (Graphics_GetBg3AffineXOffset() << 8) + (r << 8);
    }
    if (gGraphicsHBlankEffectState.f4 != 0 && (s32)vc < 0xc0) {
        if (gGraphicsHBlankEffectState.f0 != 0 && DualScreen3D_GetSwapParity() == 0) {
            if (gGraphicsHBlankEffectState.f18 != 0) {
                if ((s32)vc <= 0x40) { SETD(0xf00); } else { SETD(0x1f00); }
            } else {
                if ((s32)vc >= 0x80) { SETD(0xf00); } else { SETD(0x1f00); }
            }
        } else if (gGraphicsHBlankEffectState.f0 == 0 && DualScreen3D_GetSwapParity() != 0) {
            if (gGraphicsHBlankEffectState.f18 != 0) {
                if ((s32)vc <= 0x40) { SETD(0xf00); } else { SETD(0x1f00); }
            } else {
                if ((s32)vc >= 0x80) { SETD(0xf00); } else { SETD(0x1f00); }
            }
        } else {
            SETD(0x1f00);
        }
    } else {
        SETD(0x1f00);
    }
    ((u32 *)gOsIrqHandlerTable)[0xffe] |= 2;
}

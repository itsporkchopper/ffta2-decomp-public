#include "types.h"
#pragma opt_lifetimes off
typedef struct { u8 pad0[0x1e0]; s32 releaseFadeAlphaMultiplierFx12; u8 pad1[0x1ec - 0x1e4]; u8 b0 : 1; u8 b1 : 1; u8 releaseOtherCommandsFadeActive : 1; u8 releaseMatchingCommandsFadeActive : 1; u8 pad2[0x1f8 - 0x1ed]; s32 releaseSerial; } EfxColorModulationReleaseInstanceView;
typedef struct { u8 pad[0x1e8]; s32 initialNodeCompoundKey; } EfxColorModulationElementKeyPrefixView;
extern EfxColorModulationReleaseInstanceView *gEfxCurrentInstance;
void EfxElement_InitColorModulation(EfxColorModulationElementKeyPrefixView *element, s32 unused, u8 *rgbaModulationOut)
{
    s32 scaledAlpha;
    *(u32 *)rgbaModulationOut = 0x10101010;
    if (gEfxCurrentInstance->releaseOtherCommandsFadeActive && element->initialNodeCompoundKey != gEfxCurrentInstance->releaseSerial) {
        scaledAlpha = (rgbaModulationOut[3] * gEfxCurrentInstance->releaseFadeAlphaMultiplierFx12) >> 12;
        if (scaledAlpha < 0) scaledAlpha = 0;
        if (scaledAlpha > 0x1f) scaledAlpha = 0x1f;
        rgbaModulationOut[3] = scaledAlpha;
    }
    if (gEfxCurrentInstance->releaseMatchingCommandsFadeActive && element->initialNodeCompoundKey == gEfxCurrentInstance->releaseSerial) {
        scaledAlpha = (rgbaModulationOut[3] * gEfxCurrentInstance->releaseFadeAlphaMultiplierFx12) >> 12;
        if (scaledAlpha < 0) scaledAlpha = 0;
        if (scaledAlpha > 0x1f) scaledAlpha = 0x1f;
        rgbaModulationOut[3] = scaledAlpha;
    }
}

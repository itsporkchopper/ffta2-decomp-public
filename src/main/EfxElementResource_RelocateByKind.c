#include "types.h"

extern void EfxElementResource_RelocateBaseChannels(void *p, s32 a);
extern void func_0202befc(void *p, s32 a);
extern void EfxElementResource_RelocateAndResolveReferences(void *p, s32 a);
extern void EfxElementResource_RelocateOrthographicComponentCurves(void *p, s32 a);
extern void EfxElementResource_RelocateOamSpriteChannels(void *p, s32 a);
extern void EfxElementResource_RelocateBg3Curves(void *p, s32 a);
extern void EfxElementResource_RelocateHBlankWaveCurves(void *p, s32 a);
extern void EfxElementResource_RelocateActorPaletteTransformCurves(void *p, s32 a);
extern void EfxElementResource_RelocateSceneColorTransformCurves(void *p, s32 a);
extern void EfxElementResource_RelocateFogCurves(void *p, s32 a);
extern void func_020f018c(void *p, s32 a);
extern void EfxElementResource_RelocateDualScreen3DCurves(void *p, s32 a);

void EfxElementResource_RelocateByKind(u8 *p, s32 a)
{
    switch (p[0x44]) {
    case 0: EfxElementResource_RelocateBaseChannels(p, a); break;
    case 2: func_0202befc(p, a); break;
    case 5: EfxElementResource_RelocateAndResolveReferences(p, a); break;
    case 0xa2: EfxElementResource_RelocateOrthographicComponentCurves(p, a); break;
    case 13: EfxElementResource_RelocateOamSpriteChannels(p, a); break;
    case 14: EfxElementResource_RelocateBg3Curves(p, a); break;
    case 0xd2: EfxElementResource_RelocateHBlankWaveCurves(p, a); break;
    case 0xd4: EfxElementResource_RelocateActorPaletteTransformCurves(p, a); break;
    case 0xd5: EfxElementResource_RelocateSceneColorTransformCurves(p, a); break;
    case 0xd6: EfxElementResource_RelocateFogCurves(p, a); break;
    case 15: func_020f018c(p, a); break;
    case 16: EfxElementResource_RelocateDualScreen3DCurves(p, a); break;
    case 1: case 3: case 4: case 6: case 7: case 8: case 9: case 10: case 11: case 12:
        break;
    }
}

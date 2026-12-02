#include "types.h"
#include "efx_element.h"
extern void EfxElementResource_RelocateBaseChannels(EfxElementResource *p, s32 a);
extern void EfxElementResource_RelocateSpriteCurves(EfxSpriteElementResource *p, s32 relocationDelta);
extern void EfxElementResource_RelocateAndResolveReferences(EfxMeshElementResource *elementResource, s32 relocationDelta);
extern void EfxElementResource_RelocateOrthographicComponentCurves(EfxOrthographicElementResource *p, s32 relocationDelta);
extern void EfxElementResource_RelocateOamSpriteChannels(EfxOamSpriteElementResource *p, s32 a);
extern void EfxElementResource_RelocateBg3Curves(EfxBg3ElementResource *p, s32 a);
extern void EfxElementResource_RelocateHBlankWaveCurves(EfxHBlankElementResource *p, s32 a);
extern void EfxElementResource_RelocateActorPaletteTransformCurves(EfxActorPaletteElementResource *p, s32 a);
extern void EfxElementResource_RelocateSceneColorTransformCurves(EfxSceneColorElementResource *elementResource, s32 relocationDelta);
extern void EfxElementResource_RelocateFogCurves(EfxFogElementResource *p, s32 a);
extern void EfxElementResource_RelocatePositionHistoryChannels(EfxRibbonElementResource *p, s32 a);
extern void EfxElementResource_RelocateDualScreen3DCurves(EfxDualScreen3DElementResource *p, s32 a);

void EfxElementResource_RelocateByKind(EfxElementResource *p, s32 relocationDelta)
{
    switch (p->kind) {
    case EFX_ELEMENT_KIND_MOTION: EfxElementResource_RelocateBaseChannels(p, relocationDelta); break;
    case EFX_ELEMENT_KIND_SPRITE: EfxElementResource_RelocateSpriteCurves((EfxSpriteElementResource *)p, relocationDelta); break;
    case EFX_ELEMENT_KIND_MESH: EfxElementResource_RelocateAndResolveReferences((EfxMeshElementResource *)p, relocationDelta); break;
    case EFX_ELEMENT_KIND_ORTHOGRAPHIC: EfxElementResource_RelocateOrthographicComponentCurves((EfxOrthographicElementResource *)p, relocationDelta); break;
    case EFX_ELEMENT_KIND_OAM_SPRITE: EfxElementResource_RelocateOamSpriteChannels((EfxOamSpriteElementResource *)p, relocationDelta); break;
    case EFX_ELEMENT_KIND_BG3: EfxElementResource_RelocateBg3Curves((EfxBg3ElementResource *)p, relocationDelta); break;
    case EFX_ELEMENT_KIND_HBLANK_WAVE: EfxElementResource_RelocateHBlankWaveCurves((EfxHBlankElementResource *)p, relocationDelta); break;
    case EFX_ELEMENT_KIND_ACTOR_PALETTE: EfxElementResource_RelocateActorPaletteTransformCurves((EfxActorPaletteElementResource *)p, relocationDelta); break;
    case EFX_ELEMENT_KIND_SCENE_COLOR: EfxElementResource_RelocateSceneColorTransformCurves((EfxSceneColorElementResource *)p, relocationDelta); break;
    case EFX_ELEMENT_KIND_FOG: EfxElementResource_RelocateFogCurves((EfxFogElementResource *)p, relocationDelta); break;
    case EFX_ELEMENT_KIND_RIBBON: EfxElementResource_RelocatePositionHistoryChannels((EfxRibbonElementResource *)p, relocationDelta); break;
    case EFX_ELEMENT_KIND_DUAL_SCREEN_3D: EfxElementResource_RelocateDualScreen3DCurves((EfxDualScreen3DElementResource *)p, relocationDelta); break;
    case 1: case 3: case 4: case 6: case 7: case 8: case 9: case 10: case 11: case 12:
        break;
    }
}

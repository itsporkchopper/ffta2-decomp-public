#include "efx_node.h"
extern s32 EfxElement_UpdateHBlankWave(EfxHBlankElement *element, EfxNode *nodeContext, s32 evaluationIncrementFx12);
extern s32 EfxElement_UpdateSceneColorAndTransforms(EfxSceneColorElement *element, EfxNode *nodeContext, s32 evaluationIncrementFx12);
s32 EfxElement_UpdateByKind(EfxElement *element, EfxNode *nodeContext, s32 increment)
{
    switch (element->kind) {
    case 0: return EfxElement_UpdateCommonState(element, nodeContext, increment);
    case 2: return EfxElement_UpdateSprite((EfxSpriteElement *)element, nodeContext, increment);
    case 5: return EfxElement_UpdateMesh((EfxMeshElement *)element, nodeContext, increment);
    case 0xa2: return EfxElement_UpdateWithTransformedPosition((EfxOrthographicElement *)element, nodeContext, increment);
    case 0xd: return EfxElement_UpdateOamSprites((EfxOamSpriteElement *)element, nodeContext, increment);
    case 0xe: return EfxElement_UpdateBg3((EfxBg3Element *)element, nodeContext, increment);
    case 0xd2: return EfxElement_UpdateHBlankWave((EfxHBlankElement *)element, nodeContext, increment);
    case 0xd4: return BattleEffect_UpdateActorColorAndTransforms((EfxActorPaletteElement *)element, nodeContext, increment);
    case 0xd5: return EfxElement_UpdateSceneColorAndTransforms((EfxSceneColorElement *)element, nodeContext, increment);
    case 0xd6: return EfxElement_UpdateFog((EfxFogElement *)element, nodeContext, increment);
    case 1: case 3: case 4: case 6: case 7: case 8: case 9: case 10: case 11: case 12: break;
    case 0xf: return EfxElement_UpdateRibbonSegments((EfxRibbonElement *)element, nodeContext, increment);
    case 0x10: return EfxElement_UpdateDualScreen3D((EfxDualScreen3DElement *)element, nodeContext, increment);
    }
    return 0;
}

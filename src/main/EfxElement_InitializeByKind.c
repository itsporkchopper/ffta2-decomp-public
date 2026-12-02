#include "efx_node.h"
extern s32 EfxElement_InitializeSprite(EfxSpriteElement *element, EfxNode *node, s32 emissionInputFx12);
extern s32 EfxElement_InitializeMesh(EfxMeshElement *element, EfxNode *emittingNode, s32 emissionInputFx12);
extern s32 EfxElement_InitializeRandomizedState(EfxOrthographicElement *element, EfxNode *node, s32 emissionInputFx12);
extern s32 EfxElement_InitializeHBlankEffect(EfxHBlankElement *element, EfxNode *nodeContext, s32 emissionInputFx12);
extern s32 BattleEffect_InitializeActorPaletteAndTransforms(EfxActorPaletteElement *element, EfxNode *emissionNode, s32 emissionInputFx12);
extern s32 EfxElement_InitializeSceneColorAndTransforms(EfxSceneColorElement *element, EfxNode *nodeContext, s32 emissionInputFx12);
extern s32 Fog_InitializeEffectState(EfxFogElement *effect, EfxNode *emissionNodeAddress, s32 emissionInputFx12);
s32 EfxElement_InitializeByKind(EfxElement *element, EfxNode *nodeContext, s32 emissionInputFx12)
{
    switch (element->kind) {
    case 0: return EfxElement_InitializeCommonState(element, nodeContext, emissionInputFx12);
    case 2: return EfxElement_InitializeSprite((EfxSpriteElement *)element, nodeContext, emissionInputFx12);
    case 5: return EfxElement_InitializeMesh((EfxMeshElement *)element, nodeContext, emissionInputFx12);
    case 0xa2: return EfxElement_InitializeRandomizedState((EfxOrthographicElement *)element, nodeContext, emissionInputFx12);
    case 0xd: return EfxElement_InitializeOamSprites((EfxOamSpriteElement *)element, nodeContext, emissionInputFx12);
    case 0xe: return EfxElement_InitializeBg3((EfxBg3Element *)element, nodeContext, emissionInputFx12);
    case 0xd2: return EfxElement_InitializeHBlankEffect((EfxHBlankElement *)element, nodeContext, emissionInputFx12);
    case 0xd4: return BattleEffect_InitializeActorPaletteAndTransforms((EfxActorPaletteElement *)element, nodeContext, emissionInputFx12);
    case 0xd5: return EfxElement_InitializeSceneColorAndTransforms((EfxSceneColorElement *)element, nodeContext, emissionInputFx12);
    case 0xd6: return Fog_InitializeEffectState((EfxFogElement *)element, nodeContext, emissionInputFx12);
    case 1: case 3: case 4: case 6: case 7: case 8: case 9: case 10: case 11: case 12: break;
    case 0xf: return EfxElement_InitializeRibbonSegments((EfxRibbonElement *)element, nodeContext, emissionInputFx12);
    case 0x10: return EfxElement_InitializeDualScreen3D((EfxDualScreen3DElement *)element, nodeContext, emissionInputFx12);
    }
    return 0;
}

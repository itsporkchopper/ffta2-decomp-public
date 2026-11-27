#include "types.h"
extern s32 EfxElement_InitializeCommonState(u8 *p, s32 a, s32 b);
extern s32 EfxElement_InitializeSprite(u8 *p, s32 a, s32 b);
extern s32 EfxElement_InitializeMesh(u8 *p, s32 a, s32 b);
extern s32 EfxElement_InitializeRandomizedState(u8 *p, s32 a, s32 b);
extern s32 EfxElement_InitializeOamSprites(u8 *p, s32 a, s32 b);
extern s32 EfxElement_InitializeBg3(u8 *p, s32 a, s32 b);
extern s32 EfxElement_InitializeHBlankEffect(u8 *p, s32 a, s32 b);
extern s32 BattleEffect_InitializeActorPaletteAndTransforms(u8 *p, s32 a, s32 b);
extern s32 EfxElement_InitializeSceneColorAndTransforms(u8 *p, s32 a, s32 b);
extern s32 Fog_InitializeEffectState(u8 *p, s32 a, s32 b);
extern s32 EfxElement_InitializeRibbonSegments(u8 *p, s32 a, s32 b);
extern s32 EfxElement_InitializeDualScreen3D(u8 *p, s32 a, s32 b);
s32 EfxElement_InitializeByKind(u8 *element, s32 nodeContext, s32 b)
{
    switch (*element) {
    case 0: return EfxElement_InitializeCommonState(element, nodeContext, b);
    case 2: return EfxElement_InitializeSprite(element, nodeContext, b);
    case 5: return EfxElement_InitializeMesh(element, nodeContext, b);
    case 0xa2: return EfxElement_InitializeRandomizedState(element, nodeContext, b);
    case 0xd: return EfxElement_InitializeOamSprites(element, nodeContext, b);
    case 0xe: return EfxElement_InitializeBg3(element, nodeContext, b);
    case 0xd2: return EfxElement_InitializeHBlankEffect(element, nodeContext, b);
    case 0xd4: return BattleEffect_InitializeActorPaletteAndTransforms(element, nodeContext, b);
    case 0xd5: return EfxElement_InitializeSceneColorAndTransforms(element, nodeContext, b);
    case 0xd6: return Fog_InitializeEffectState(element, nodeContext, b);
    case 1: case 3: case 4: case 6: case 7: case 8: case 9: case 10: case 11: case 12: break;
    case 0xf: return EfxElement_InitializeRibbonSegments(element, nodeContext, b);
    case 0x10: return EfxElement_InitializeDualScreen3D(element, nodeContext, b);
    }
    return 0;
}

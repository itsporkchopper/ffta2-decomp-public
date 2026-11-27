#include "types.h"
extern s32 EfxElement_UpdateCommonState(u8 *p, s32 a, s32 b);
extern s32 EfxElement_UpdateSprite(u8 *p, s32 a, s32 b);
extern s32 EfxElement_UpdateMesh(u8 *p, s32 a, s32 b);
extern s32 EfxElement_UpdateWithTransformedPosition(u8 *p, s32 a, s32 b);
extern s32 EfxElement_UpdateOamSprites(u8 *p, s32 a, s32 b);
extern s32 EfxElement_UpdateBg3(u8 *p, s32 a, s32 b);
extern s32 EfxElement_UpdateHBlankWave(u8 *p, s32 a, s32 b);
extern s32 BattleEffect_UpdateActorColorAndTransforms(u8 *p, s32 a, s32 b);
extern s32 EfxElement_UpdateSceneColorAndTransforms(u8 *p, s32 a, s32 b);
extern s32 EfxElement_UpdateFog(u8 *p, s32 a, s32 b);
extern s32 EfxElement_UpdateRibbonSegments(u8 *p, s32 a, s32 b);
extern s32 EfxElement_UpdateDualScreen3D(u8 *p, s32 a, s32 b);
s32 EfxElement_UpdateByKind(u8 *element, s32 nodeContext, s32 increment)
{
    switch (*element) {
    case 0: return EfxElement_UpdateCommonState(element, nodeContext, increment);
    case 2: return EfxElement_UpdateSprite(element, nodeContext, increment);
    case 5: return EfxElement_UpdateMesh(element, nodeContext, increment);
    case 0xa2: return EfxElement_UpdateWithTransformedPosition(element, nodeContext, increment);
    case 0xd: return EfxElement_UpdateOamSprites(element, nodeContext, increment);
    case 0xe: return EfxElement_UpdateBg3(element, nodeContext, increment);
    case 0xd2: return EfxElement_UpdateHBlankWave(element, nodeContext, increment);
    case 0xd4: return BattleEffect_UpdateActorColorAndTransforms(element, nodeContext, increment);
    case 0xd5: return EfxElement_UpdateSceneColorAndTransforms(element, nodeContext, increment);
    case 0xd6: return EfxElement_UpdateFog(element, nodeContext, increment);
    case 1: case 3: case 4: case 6: case 7: case 8: case 9: case 10: case 11: case 12: break;
    case 0xf: return EfxElement_UpdateRibbonSegments(element, nodeContext, increment);
    case 0x10: return EfxElement_UpdateDualScreen3D(element, nodeContext, increment);
    }
    return 0;
}

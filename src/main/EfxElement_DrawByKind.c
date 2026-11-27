#include "types.h"
typedef struct { u8 pad[0x4d]; u8 drawToggleThreshold; } C;
typedef struct { u8 type; u8 drawToggleBit : 1; u16 cnt; u8 pad2[0x10 - 4]; C *elementResource; } O;
extern void EfxElement_DrawSpriteResource(O *o, s32 q);
extern void EfxElement_DrawMeshComponents(O *o, s32 q);
extern void EfxElement_DrawOrthographicComponents(O *o, s32 q);
extern void EfxElement_DrawOamSprites(O *o, s32 q);
extern void EfxElement_ApplyBg3BlendAndQueueAffine(O *o, s32 q);
extern void BattleEffect_NoopDraw(O *o, s32 q);
extern void EfxElement_NoopSceneColorDraw(O *o, s32 q);
extern void Fog_NoopDraw(O *o, s32 q);
extern void EfxElement_DrawRibbonSegments(O *o, s32 q);
extern void EfxElement_DrawTransformed3DQuad(O *o, s32 q);
void EfxElement_DrawByKind(O *element, s32 nodeContext)
{
    if (element->elementResource->drawToggleThreshold != 0) {
        element->cnt++;
        if (element->cnt >= element->elementResource->drawToggleThreshold) {
            element->cnt -= element->elementResource->drawToggleThreshold;
            element->drawToggleBit = element->drawToggleBit ^ 1;
            if (element->drawToggleBit) return;
        }
    }
    switch (element->type) {
    case 2: EfxElement_DrawSpriteResource(element, nodeContext); break;
    case 5: EfxElement_DrawMeshComponents(element, nodeContext); break;
    case 0xa2: EfxElement_DrawOrthographicComponents(element, nodeContext); break;
    case 0xd: EfxElement_DrawOamSprites(element, nodeContext); break;
    case 0xe: EfxElement_ApplyBg3BlendAndQueueAffine(element, nodeContext); break;
    case 0xd2: break;
    case 0xd4: BattleEffect_NoopDraw(element, nodeContext); break;
    case 0xd5: EfxElement_NoopSceneColorDraw(element, nodeContext); break;
    case 0xd6: Fog_NoopDraw(element, nodeContext); break;
    case 0: case 1: case 3: case 4: case 6: case 7: case 8: case 9: case 10: case 11: case 12: break;
    case 0xf: EfxElement_DrawRibbonSegments(element, nodeContext); break;
    case 0x10: EfxElement_DrawTransformed3DQuad(element, nodeContext); break;
    }
}

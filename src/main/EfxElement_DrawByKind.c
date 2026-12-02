#include "efx_element.h"

void EfxElement_DrawByKind(EfxElement *element, struct EfxNode *nodeContext)
{
    if (element->elementResource->drawSkipPeriod != 0) {
        element->drawSkipCounter++;
        if (element->drawSkipCounter >= element->elementResource->drawSkipPeriod) {
            element->drawSkipCounter -= element->elementResource->drawSkipPeriod;
            element->drawSkipPhase = element->drawSkipPhase ^ 1;
            if (element->drawSkipPhase) return;
        }
    }
    switch (element->kind) {
    case 2: EfxElement_DrawSpriteResource((EfxSpriteElement *)element, nodeContext); break;
    case 5: EfxElement_DrawMeshComponents((EfxMeshElement *)element); break;
    case 0xa2: EfxElement_DrawOrthographicComponents((EfxOrthographicElement *)element); break;
    case 0xd: EfxElement_DrawOamSprites((EfxOamSpriteElement *)element); break;
    case 0xe: EfxElement_ApplyBg3BlendAndQueueAffine((EfxBg3Element *)element); break;
    case 0xd2: break;
    case 0xd4: BattleEffect_NoopDraw(); break;
    case 0xd5: EfxElement_NoopSceneColorDraw(); break;
    case 0xd6: Fog_NoopDraw(); break;
    case 0: case 1: case 3: case 4: case 6: case 7: case 8: case 9: case 10: case 11: case 12: break;
    case 0xf: EfxElement_DrawRibbonSegments((EfxRibbonElement *)element); break;
    case 0x10: EfxElement_DrawTransformed3DQuad((EfxDualScreen3DElement *)element); break;
    }
}

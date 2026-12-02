#include "efx_transform_attachment.h"
#include "efx_node.h"
#include "efx_sequence_state.h"

extern void EfxElement_ReleaseHBlankEffect();
extern void BattleEffect_RestoreActorsAndReleasePaletteBuffers(EfxActorPaletteElement *);
extern void EfxElement_RestoreSceneColorAndTransforms(EfxSceneColorElement *);
extern void Fog_CleanupEffectState(EfxFogElement *);
extern void EfxElement_ReleaseOamHBlankState(EfxOamSpriteElement *);
extern void EfxElement_QueueMainBg3TilemapClear(EfxBg3Element *);
extern void EfxElement_Reset3DRenderState(EfxDualScreen3DElement *);

void EfxElement_Release(EfxElement *element, EfxNode *node)
{
    if (element->elementResource->createKeyedTransform) {
        EfxTransform_ReleaseByKeyAndContext((u16)(u32)element, gEfxCurrentCommandContext->attachmentContextIndex);
    }
    switch (element->kind) {
    case 0xd2:
        EfxElement_ReleaseHBlankEffect();
        break;
    case 0xd4:
        BattleEffect_RestoreActorsAndReleasePaletteBuffers((EfxActorPaletteElement *)element);
        break;
    case 0xd5:
        EfxElement_RestoreSceneColorAndTransforms((EfxSceneColorElement *)element);
        break;
    case 0xd6:
        Fog_CleanupEffectState((EfxFogElement *)element);
        break;
    case 0xd:
        EfxElement_ReleaseOamHBlankState((EfxOamSpriteElement *)element);
        break;
    case 0xe:
        EfxElement_QueueMainBg3TilemapClear((EfxBg3Element *)element);
        break;
    case 0x10:
        EfxElement_Reset3DRenderState((EfxDualScreen3DElement *)element);
        break;
    }
    if (node->freeHead != 0) {
        node->freeHead->prev = element;
    }
    if (element->prev != 0) {
        element->prev->next = element->next;
    } else {
        node->activeHead = element->next;
    }
    if (element->next != 0) {
        element->next->prev = element->prev;
    } else {
        node->activeTail = element->prev;
    }
    element->prev = 0;
    element->next = node->freeHead;
    node->freeHead = element;
}

#include "types.h"

typedef struct { u8 pad[0x4b]; u8 pad4b0 : 3; u8 releaseTransformKey : 1; } Info;
typedef struct Q {
    u8 kind;
    u8 pad1[3];
    u16 h4;
    u8 pad6[0xa];
    Info *info;
    struct Q *previousElement;
    struct Q *nextElement;
} Q;
typedef struct {
    u8 pad[0xf8];
    Q *activeHead;
    Q *freeHead;
    Q *activeTail;
} R;
typedef struct { u8 pad[0xc]; s8 contextIndex; } C;

extern C *gEfxCurrentCommandContext;
extern void EfxTransform_ReleaseByKeyAndContext(s32, s32);
extern void EfxElement_ReleaseHBlankEffect();
extern void BattleEffect_RestoreActorsAndReleasePaletteBuffers(Q *);
extern void EfxElement_RestoreSceneColorAndTransforms(Q *);
extern void Fog_CleanupEffectState(Q *);
extern void EfxElement_ReleaseOamHBlankState(Q *);
extern void EfxElement_QueueMainBg3TilemapClear(Q *);
extern void EfxElement_Reset3DRenderState(Q *);

void EfxElement_Release(Q *element, R *node)
{
    if (element->info->releaseTransformKey) {
        EfxTransform_ReleaseByKeyAndContext((u16)(u32)element, gEfxCurrentCommandContext->contextIndex);
    }
    switch (element->kind) {
    case 0xd2:
        EfxElement_ReleaseHBlankEffect();
        break;
    case 0xd4:
        BattleEffect_RestoreActorsAndReleasePaletteBuffers(element);
        break;
    case 0xd5:
        EfxElement_RestoreSceneColorAndTransforms(element);
        break;
    case 0xd6:
        Fog_CleanupEffectState(element);
        break;
    case 0xd:
        EfxElement_ReleaseOamHBlankState(element);
        break;
    case 0xe:
        EfxElement_QueueMainBg3TilemapClear(element);
        break;
    case 0x10:
        EfxElement_Reset3DRenderState(element);
        break;
    }
    if (node->freeHead != 0) {
        node->freeHead->previousElement = element;
    }
    if (element->previousElement != 0) {
        element->previousElement->nextElement = element->nextElement;
    } else {
        node->activeHead = element->nextElement;
    }
    if (element->nextElement != 0) {
        element->nextElement->previousElement = element->previousElement;
    } else {
        node->activeTail = element->previousElement;
    }
    element->previousElement = 0;
    element->nextElement = node->freeHead;
    node->freeHead = element;
}

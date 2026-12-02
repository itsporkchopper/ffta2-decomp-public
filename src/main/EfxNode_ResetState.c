#include "types.h"

#include "efx_node.h"

extern void Mem_FreeAny(void *);

void EfxNode_ResetState(EfxNode *node, u8 v)
{
    if (node->elementPool != 0) Mem_FreeAny(node->elementPool);
    node->initialized = 0;
    node->unk_0d = v;
    node->compoundKey = 0;
    node->commandEntryId = 0;
    node->resourceId = 0;
    node->elementCapacity = 0;
    node->sequentialSampleIndex = 0;
    node->emittedElementCount = 0;
    node->emissionLifetimeTicks = 0;
    node->emissionAccumulatorFx12 = 0;
    node->wholeEmissionAccumulator = 0;
    node->emissionCheckAccumulatorFx12 = 0;
    node->nodeResource = 0;
    node->elementPool = 0;
    node->activeHead = 0;
    node->freeHead = 0;
    node->sourceElement = 0;
    node->alternatingFlipX = 1;
    node->alternatingFlipY = 1;
    node->sequenceAttachmentPlaybackEnabled = 0;
    node->suppressNewEmission = 0;
    node->attachmentIndex = 0;
    node->basisReference.x = 0;
    node->basisReference.y = 0x1000;
    node->basisReference.z = 0;
}

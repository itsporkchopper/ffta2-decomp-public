#include "types.h"

typedef struct {
    u8 pad0[0xc];
    u8 f0c;
    u8 f0d;
    u8 commandEntryId;
    u8 nodeResourceId;
    u32 compoundKey;
    u16 elementCapacity;
    u16 sequentialEmissionIndex;
    u32 emittedElementCount, emissionLifetimeTicks, emissionAccumulatorFx12, wholeEmissionAccumulator, emissionCheckAccumulatorFx12;
    u8 pad2c[0xec - 0x2c];
    u32 nodeResourceAddress;
    u32 elementResourceAddress;
    u32 elementPool, activeElements, freeElements;
    u32 activeElementTail;
    u32 sourceElementAddress;
    u8 alternatingFlipX : 1;
    u8 alternatingFlipY : 1;
    u8 sequenceAttachmentPlaybackEnabled : 1;
    u8 suppressNewEmission;
    u8 pad10a;
    u8 contextIndex;
    u8 pad10c[0x12c - 0x10c];
    u32 emissionBasisReferenceX, emissionBasisReferenceY, emissionBasisReferenceZ;
} EfxNodeResetAccessView;

extern void Mem_FreeAny(u32);

void EfxNode_ResetState(EfxNodeResetAccessView *node, u8 v)
{
    if (node->elementPool != 0) Mem_FreeAny(node->elementPool);
    node->f0c = 0;
    node->f0d = v;
    node->compoundKey = 0;
    node->commandEntryId = 0;
    node->nodeResourceId = 0;
    node->elementCapacity = 0;
    node->sequentialEmissionIndex = 0;
    node->emittedElementCount = 0;
    node->emissionLifetimeTicks = 0;
    node->emissionAccumulatorFx12 = 0;
    node->wholeEmissionAccumulator = 0;
    node->emissionCheckAccumulatorFx12 = 0;
    node->nodeResourceAddress = 0;
    node->elementPool = 0;
    node->activeElements = 0;
    node->freeElements = 0;
    node->sourceElementAddress = 0;
    node->alternatingFlipX = 1;
    node->alternatingFlipY = 1;
    node->sequenceAttachmentPlaybackEnabled = 0;
    node->suppressNewEmission = 0;
    node->contextIndex = 0;
    node->emissionBasisReferenceX = 0;
    node->emissionBasisReferenceY = 0x1000;
    node->emissionBasisReferenceZ = 0;
}

#include "types.h"

#include "efx_node.h"

void EfxNode_InitContext(void)
{
    s32 referenceRecordIndex = 0;
    gEfxCurrentNodeContext->head = 0;
    gEfxCurrentNodeContext->tail = 0;
    gEfxCurrentNodeContext->elapsedTicks = 0;
    goto c;
b:
    gEfxCurrentNodeContext->transformKeyReferences[referenceRecordIndex].compoundKey = -1;
    referenceRecordIndex++;
c:
    if (referenceRecordIndex < 0x20) goto b;
}

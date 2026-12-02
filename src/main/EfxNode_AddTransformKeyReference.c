#include "types.h"

#include "efx_node.h"

void EfxNode_AddTransformKeyReference(s32 compoundKey, s32 contextIndex)
{
    EfxTransformKeyReference *referenceRecord = gEfxCurrentNodeContext->transformKeyReferences;
    s32 i = 0;
    goto c;
bd:
    if (referenceRecord->compoundKey == compoundKey && referenceRecord->attachmentIndex == contextIndex) {
        referenceRecord->referenceCount++;
        return;
    }
    if (referenceRecord->compoundKey == -1) {
        referenceRecord->compoundKey = compoundKey;
        referenceRecord->attachmentIndex = contextIndex;
        referenceRecord->referenceCount = 1;
        referenceRecord->releasePending = 0;
        return;
    }
    i++;
    referenceRecord++;
c:
    if (i < 0x20) goto bd;
}

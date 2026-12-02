#include "types.h"

#include "efx_node.h"

u32 EfxNode_RemoveTransformKeyReference(s32 compoundKey, s32 contextIndex)
{
    EfxTransformKeyReference *referenceRecord = gEfxCurrentNodeContext->transformKeyReferences;
    s32 i = 0;
    EfxTransformKeyReference *nextRecord;
    goto c;
bd:
    if (referenceRecord->compoundKey == -1) return 1;
    if (referenceRecord->compoundKey == compoundKey && referenceRecord->attachmentIndex == contextIndex) {
        referenceRecord->referenceCount--;
        if (referenceRecord->referenceCount == 0) {
            if (referenceRecord->releasePending) {
                nextRecord = referenceRecord + 1;
                goto c2;
            b2:
                referenceRecord->compoundKey = nextRecord->compoundKey;
                referenceRecord->attachmentIndex = nextRecord->attachmentIndex;
                referenceRecord->referenceCount = nextRecord->referenceCount;
                if (referenceRecord->compoundKey == -1) goto d2;
                i++;
                referenceRecord++;
                nextRecord++;
            c2:
                if (i < 0x1f) goto b2;
            d2:
                referenceRecord->compoundKey = -1;
                return 0;
            }
        }
        return 1;
    }
    i++;
    referenceRecord++;
c:
    if (i < 0x20) goto bd;
    return 1;
}

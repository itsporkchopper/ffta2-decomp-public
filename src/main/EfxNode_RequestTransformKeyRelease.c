#include "types.h"

#include "efx_node.h"

u32 EfxNode_RequestTransformKeyRelease(s32 serial, s32 contextIndex)
{
    EfxTransformKeyReference *referenceRecord = gEfxCurrentNodeContext->transformKeyReferences;
    s32 i = 0;
    EfxTransformKeyReference *nextRecord;
    goto c;
bd:
    if (referenceRecord->compoundKey == -1) return 1;
    if ((u8)referenceRecord->compoundKey == serial && referenceRecord->attachmentIndex == contextIndex) {
        if (referenceRecord->referenceCount == 0) {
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
        } else {
            referenceRecord->releasePending = 1;
            return 1;
        }
    }
    i++;
    referenceRecord++;
c:
    if (i < 0x20) goto bd;
    return 1;
}

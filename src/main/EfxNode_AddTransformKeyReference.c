#include "types.h"

typedef struct E { s32 id; s8 contextIndex; u8 releasePending : 1; u8 pad : 7; s16 cnt; } E;
typedef struct G { s32 f0, f4, f8; E referenceRecords[0x20]; } G;
extern G *gEfxCurrentNodeContext;

void EfxNode_AddTransformKeyReference(s32 id, s32 contextIndex)
{
    E *referenceRecord = gEfxCurrentNodeContext->referenceRecords;
    s32 i = 0;
    goto c;
bd:
    if (referenceRecord->id == id && referenceRecord->contextIndex == contextIndex) {
        referenceRecord->cnt++;
        return;
    }
    if (referenceRecord->id == -1) {
        referenceRecord->id = id;
        referenceRecord->contextIndex = contextIndex;
        referenceRecord->cnt = 1;
        referenceRecord->releasePending = 0;
        return;
    }
    i++;
    referenceRecord++;
c:
    if (i < 0x20) goto bd;
}

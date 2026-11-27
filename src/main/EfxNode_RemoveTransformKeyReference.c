#include "types.h"

typedef struct E { s32 id; s8 contextIndex; u8 releasePending : 1; u8 pad : 7; s16 cnt; } E;
typedef struct G { s32 f0, f4, f8; E referenceRecords[0x20]; } G;
extern G *gEfxCurrentNodeContext;

u32 EfxNode_RemoveTransformKeyReference(s32 id, s32 contextIndex)
{
    E *referenceRecord = gEfxCurrentNodeContext->referenceRecords;
    s32 i = 0;
    E *nextRecord;
    goto c;
bd:
    if (referenceRecord->id == -1) return 1;
    if (referenceRecord->id == id && referenceRecord->contextIndex == contextIndex) {
        referenceRecord->cnt--;
        if (referenceRecord->cnt == 0) {
            if (referenceRecord->releasePending) {
                nextRecord = referenceRecord + 1;
                goto c2;
            b2:
                referenceRecord->id = nextRecord->id;
                referenceRecord->contextIndex = nextRecord->contextIndex;
                referenceRecord->cnt = nextRecord->cnt;
                if (referenceRecord->id == -1) goto d2;
                i++;
                referenceRecord++;
                nextRecord++;
            c2:
                if (i < 0x1f) goto b2;
            d2:
                referenceRecord->id = -1;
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

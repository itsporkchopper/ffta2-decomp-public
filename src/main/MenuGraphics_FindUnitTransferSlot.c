#include "types.h"
typedef struct { void *f0; void *key; u32 f8; u32 fc; } E16;
extern E16 *gMenuGraphicsUnitResourceState;
E16 *MenuGraphics_FindUnitTransferSlot(void *k)
{
    E16 *t;
    s32 i;
    if (k == 0) return 0;
    i = 0;
    t = gMenuGraphicsUnitResourceState;
    goto cond;
body:
    if (t[i].key == k) return &t[i];
    i++;
cond:
    if (i < 9) goto body;
    return 0;
}

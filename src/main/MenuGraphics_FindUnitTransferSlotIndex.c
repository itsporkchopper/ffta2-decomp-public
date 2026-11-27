#include "types.h"
typedef struct { void *f0; void *key; u32 f8; u32 fc; } E16;
extern E16 *data_0213050c;
s8 MenuGraphics_FindUnitTransferSlotIndex(void *k)
{
    E16 *t;
    u8 i;
    if (k == 0) return 0;
    i = 0;
    t = data_0213050c;
    goto cond;
body:
    if (t[i].key == k) return i;
    i++;
cond:
    if (i < 9) goto body;
    return -1;
}

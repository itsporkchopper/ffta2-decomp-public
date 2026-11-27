#include "types.h"
typedef struct { u8 used; u8 p1[3]; void *key; u32 f8; u32 fc; } E16;
extern E16 *gMenuGraphicsUnitResourceState;
void MenuGraphics_ReleaseUnitTransferSlot(void *k)
{
    E16 *t;
    u8 i;
    i = 0;
    t = gMenuGraphicsUnitResourceState;
    goto cond;
body:
    if (t[i].key == k) {
        t[i].used = 0;
        gMenuGraphicsUnitResourceState[i].key = 0;
        return;
    }
    i++;
cond:
    if (i < 9) goto body;
}

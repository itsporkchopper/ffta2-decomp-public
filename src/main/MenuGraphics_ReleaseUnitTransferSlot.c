#include "types.h"
typedef struct { u8 used; u8 p1[3]; void *key; u32 f8; u32 fc; } E16;
extern E16 *data_0213050c;
void MenuGraphics_ReleaseUnitTransferSlot(void *k)
{
    E16 *t;
    u8 i;
    i = 0;
    t = data_0213050c;
    goto cond;
body:
    if (t[i].key == k) {
        t[i].used = 0;
        data_0213050c[i].key = 0;
        return;
    }
    i++;
cond:
    if (i < 9) goto body;
}

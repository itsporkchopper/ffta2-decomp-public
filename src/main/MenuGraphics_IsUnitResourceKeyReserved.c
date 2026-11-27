#include "types.h"
typedef struct { u8 used; u8 p1[3]; u32 key; u32 f8; u32 fc; } E16;
extern E16 *gMenuGraphicsUnitResourceState;
s32 MenuGraphics_IsUnitResourceKeyReserved(u32 k)
{
    E16 *t;
    u8 i;
    i = 0;
    t = gMenuGraphicsUnitResourceState;
    goto cond;
body:
    if (t[i].used == 1 && t[i].key == k) return 1;
    i++;
cond:
    if (i < 9) goto body;
    return 0;
}

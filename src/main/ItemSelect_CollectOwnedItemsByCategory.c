#include "types.h"

typedef struct { u8 pad[4]; u8 b4; } R;
extern s32 Inventory_GetOwnedCount(u32 a);
extern R *SystemData_GetExtendedItemRecord(u32 a);

u32 ItemSelect_CollectOwnedItemsByCategory(u32 a, u16 *buf, s32 max)
{
    s32 i;
    u32 n;
    R *r;
    i = n = 0;
    goto cond;
body:
    if (Inventory_GetOwnedCount((u16)(i + 0x1af)) == 0) goto next;
    if (a != 0xff) {
        r = SystemData_GetExtendedItemRecord(i + 0x1af);
        if (r == 0) goto next;
        if (r->b4 != a) goto next;
    }
    if (buf != 0 && max != 0) buf[n] = i + 0x1af;
    n = (n + 1) & 0xff;
    if (max == 0) goto next;
    if ((s32)n >= max) goto done;
next:
    i++;
cond:
    if (i < 0xcc) goto body;
done:
    return n;
}

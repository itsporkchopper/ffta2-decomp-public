#include "types.h"

extern void ItemSelect_SetItemFlags(void *p, u32 id, u32 mask, u32 set);

void ItemSelect_SetItemRowMarkerVisible(u8 *o, u32 id, u32 set)
{
    u8 *p = 0;
    if (o == 0) return;
    if (o[0x7c] == 0x13) p = o + 0x374;
    if (p == 0) return;
    ItemSelect_SetItemFlags(p, id, 2, set);
}

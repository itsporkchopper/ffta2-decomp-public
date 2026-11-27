#include "types.h"

typedef struct {
    u16 id;
    u8 pad[1];
    s8 n;
} E;

extern u32 Inventory_CountOwnedEntries(void);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern E *Inventory_GetOwnedEntryByOrdinal(u32 i);
extern u32 Shop_IsItemInSellCategory(u32 v, s32 sel);

u32 Shop_CollectSellCategoryItems(u16 *out, s32 sel)
{
    u32 i;
    u8 n;
    u32 cnt;
    E *e;

    n = 0;
    cnt = Inventory_CountOwnedEntries();
    MI_CpuFill8(out, n, 0x198);
    i = n;
    goto cond;
body:
    e = Inventory_GetOwnedEntryByOrdinal(i);
    if (e->n > 0 && Shop_IsItemInSellCategory(e->id, sel) != 0) {
        out[n] = e->id;
        n++;
    }
    i++;
cond:
    if (i < cnt) goto body;
    return n;
}

#include "types.h"
typedef struct { u16 id; s8 a; s8 n; } E;
typedef struct { u8 pad[0x24]; u8 lo : 4; u8 f4 : 1; } F;
extern void MI_CpuFill8(void *dst, u32 v, u32 n);
extern E *Inventory_GetEntryArrayForItem(u32 a, s32 *n);
extern s32 Inventory_MatchesItemSelectionFilter(u32 id, u32 sel);
extern F *ItemData_GetRecord(u32 id);
s32 Inventory_BuildAvailableItemList(s32 cnt, u16 *out, u32 sel)
{
    s32 n;
    E *p;
    s32 k = 0;
    s32 j;
    if (cnt <= 0) return k;
    if (out != 0) MI_CpuFill8(out, k, cnt * 2);
    p = Inventory_GetEntryArrayForItem(0, &n);
    j = 0;
    goto cond;
body:
    if (p->id != 0) {
        if (p->n > p->a) {
            if (k == cnt) goto end;
            if (Inventory_MatchesItemSelectionFilter(p->id, sel) != 0) {
                if (ItemData_GetRecord(p->id)->f4 != 0) {
                    if (out != 0) out[k] = p->id;
                    k++;
                }
            }
        }
    }
    j++;
    p++;
cond:
    if (j < n) goto body;
end:
    return k;
}

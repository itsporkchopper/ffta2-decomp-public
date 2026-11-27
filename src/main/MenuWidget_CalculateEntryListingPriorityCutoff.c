#include "types.h"
extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern u32 MenuWidget_ClassifyEntryListingPriority(u16 id);
void MenuWidget_CalculateEntryListingPriorityCutoff(u8 *out, s32 *out2)
{
    u8 c[6];
    s32 i;
    u8 *p;
    u32 acc, sum, k, r;
    MI_CpuFill8(c, 0, 6);
    i = 0;
    goto c0;
b0:
    r = MenuWidget_ClassifyEntryListingPriority(i);
    i++;
    if (r != 7 && r != 8) c[r]++;
c0:
    if (i < 0x200) goto b0;
    sum = c[0] + c[1];
    acc = 0;
    *out2 = acc;
    if (sum >= 14u) {
        *out = 2;
        return;
    }
    k = 2;
    p = c;
    goto cond;
body:
    sum = acc + p[k];
    if (sum >= 14u) {
        *out2 = 14 - acc;
        goto done;
    }
    k = (u8)(k + 1);
    acc = sum;
cond:
    if (k < 6) goto body;
done:
    *out = k;
}

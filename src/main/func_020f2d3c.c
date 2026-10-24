#pragma opt_propagation off
#include "types.h"
typedef struct { u8 b0; u8 b1; u8 b2; } E;
extern const u32 data_0211b1d8[];
extern s16 data_0211e482[];
extern s32 func_020f28a0(u32 mask, u16 id, s32 flag, void *src);
extern E *func_020f21b8(u16 id);
void func_020f2d3c(u32 idx)
{
    u32 mask = data_0211b1d8[idx];
    u8 k = 1;
    s32 mn;
    s32 i;
    s32 z;
    u8 v;
    u8 m;
    E *e;
cond:
    if (k >= 0xff) goto done;
        mn = 0x100;
        i = 0; z = i;
        goto c1;
    b1:
        if (func_020f28a0(mask, i, z, (void *)z) != 0) {
            v = func_020f21b8(i)->b2;
            if (v >= k) { if (v < mn) mn = v; }
        }
        i++;
    c1:
        if (i < 0x200) goto b1;
        if (mn == 0x100) goto done;
        m = mn;
        if (m > k) {
            i = 0; z = i;
            goto c2;
        b2:
            if (func_020f28a0(mask, i, z, (void *)z) != 0) {
                e = func_020f21b8(i);
                if (e->b2 == m) e->b2 = k;
            }
            i++;
        c2:
            if (i < 0x200) goto b2;
            data_0211e482[idx] = k;
        }
    k++;
    goto cond;
done:
    if (data_0211e482[idx] == -1) data_0211e482[idx] = k - 1;
}

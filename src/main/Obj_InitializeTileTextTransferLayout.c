#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
extern s32 EventMessage_GetTokenAdvance(u8 *p, s32 v);
extern s32 Text_IsControlCode(s32 c);
void Obj_InitializeTileTextTransferLayout(u8 *o, s32 m, s32 unused, u8 *p)
{
    s32 i;
    s32 t;
    s32 cnt;
    u8 sum;
    s32 k;
    s32 x, y;
    t = 0;
    i = sum = cnt = 0;
    o[0x371] = 2;
    goto cond;
body:
    sum = sum + EventMessage_GetTokenAdvance(p + i, 0);
    if (Text_IsControlCode(p[i]) != 0) {
        i++;
        cnt++;
    }
    i++;
cond:
    if (i < o[0x274]) goto body;
    {
        s32 v = (u8)(sum - m * (o[0x274] - 1 - cnt));
        if (v != 0) t = v;
    }
    if ((t & 7) == 0) o[0x370] = (t >> 3) + 1; else o[0x370] = (t >> 3) + 2;
    x = *(s16 *)(o + 0x12);
    y = *(s16 *)(o + 0x10);
    *(u32 *)(o + 0x374) = ((((x >> 3) + ((x & 7) >> 2)) << 5) + (y >> 3)) << 1;
    k = 1;
    goto c2;
b2:
    *(u32 *)(o + k * 4 + 0x374) = *(u32 *)(o + (k - 1) * 4 + 0x374) + 0x40;
    k++;
c2:
    if (k < o[0x371]) goto b2;
}

#include "types.h"
typedef struct { u32 f0; u8 pad[0x520 - 4]; } S;
typedef struct { u8 pad[0x378 + 0x4400]; S s[3]; } G;
extern G *data_0213050c;
extern void func_020a5828(void *p);
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_lifetimes off
void *func_020a58b4(s32 unused, s32 best)
{
    u8 *base;
    s32 i;
    u32 mn;
    s32 off;
    mn = 0xffffffff;
    base = (u8 *)data_0213050c + 0x378 + 0x4400;
    i = 0;
    goto c1;
b1:
    if (((S *)base)[i].f0 == 0) return &((S *)base)[i];
    i++;
c1:
    if (i < 3) goto b1;
    base = (u8 *)data_0213050c + 0x94 + 0x4c00;
    i = 0;
    goto c2;
b2:
    if (((S *)base)[i].f0 < mn) {
        best = i;
        mn = ((S *)base)[i].f0;
    }
    i++;
c2:
    if (i < 3) goto b2;
    off = best * 0x520;
    func_020a5828((u8 *)data_0213050c + 0x378 + 0x4400 + off);
    return (u8 *)data_0213050c + 0x378 + 0x4400 + off;
}

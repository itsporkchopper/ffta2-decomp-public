#include "types.h"
#pragma opt_loop_invariants off
typedef struct { u8 pad0; u8 first; u8 last; u8 pad3[5]; } A8;
typedef struct { u8 pad[3]; u8 link; u8 pad2[20]; } B18;
typedef struct { u8 pad[0x13c]; A8 *a; B18 *b; } St;
extern St *data_ov003_0213f0a0;
extern u32 func_ov003_0213380c(u32 x);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
BOOL func_ov003_0213c418(s32 p0, s32 q0) {
    s32 q;
    s32 p;
    volatile A8 *pa;
    s32 i;
    p = p0 + 1;
    q = q0 + 1;
    pa = &data_ov003_0213f0a0->a[p];
    i = pa->first;
    goto cond;
body:
    {
        if (func_ov003_0213380c(i) != 0) {
            B18 *b = data_ov003_0213f0a0->b;
            u32 l = b[i].link;
            if (l != 0 && l == q) {
                volatile A8 *pb = &data_ov003_0213f0a0->a[l];
                s32 j;
                j = pb->first;
                goto cond2;
            body2:
                {
                    u32 r = b[j].link;
                    if (r != 0 && p == r) return 1;
                }
                j++;
            cond2:
                if (j <= pb->last) goto body2;
            }
        }
    }
    i++;
cond:
    if (i <= pa->last) goto body;
    return 0;
}
#pragma opt_strength_reduction reset

#include "types.h"
typedef struct { u8 pad0; u8 first; u8 last; u8 pad3[5]; } A8;
typedef struct { u8 pad[3]; u8 link; u8 pad2[20]; } B18;
typedef struct { u8 pad[0x13c]; A8 *a; B18 *b; } St;
extern St *data_ov003_0213f0a0;
extern u32 func_ov003_0213380c(u32 x);
#pragma opt_strength_reduction off
BOOL func_ov003_0213c4f8(s32 p, s32 q, s32 f, s32 t) {
    A8 *pa, *pb;
    s32 i, j;
    if (f != 0) return 1;
    p = p + 1;
    q = q + 1;
    t = t + 1;
    pa = &data_ov003_0213f0a0->a[p];
    pb = &data_ov003_0213f0a0->a[q];
    i = pa->first;
    for (;;) {
        if (q == data_ov003_0213f0a0->b[i].link && func_ov003_0213380c(i) != 0) {
            j = pb->first;
            for (;;) {
                if (p == data_ov003_0213f0a0->b[j].link) {
                    if (t == q) return 1;
                    if (func_ov003_0213380c(j) != 0) return 1;
                }
                if (j == pb->last) break;
                j++;
            }
        }
        if (i == pa->last) break;
        i++;
    }
    return 0;
}
#pragma opt_strength_reduction reset

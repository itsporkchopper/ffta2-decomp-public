#include "types.h"
typedef struct { u8 pad0; u8 first; u8 last; u8 pad3[5]; } A8;
typedef struct { u8 pad[3]; u8 link; u8 pad2[20]; } B18;
typedef struct { u8 pad[0x13c]; A8 *a; B18 *b; } St;
extern St *data_ov003_0213f0a0;
extern u32 func_ov003_0213380c(u32 x);
BOOL func_ov003_0213c418(s32 p, s32 q) {
    s32 i;
    A8 *pa;
    u32 r;
    p = p + 1;
    q = q + 1;
    pa = &data_ov003_0213f0a0->a[p];
    for (i = pa->first; i <= pa->last; i++) {
        if (func_ov003_0213380c(i) != 0) {
            u32 l = data_ov003_0213f0a0->b[i].link;
            if (l != 0 && l == q) {
                A8 *pb = &data_ov003_0213f0a0->a[l];
                B18 *b = data_ov003_0213f0a0->b;
                s32 j;
                for (j = pb->first; j <= pb->last; j++) {
                    r = b[j].link;
                    if (r != 0 && p == r) return 1;
                }
            }
        }
    }
    return 0;
}

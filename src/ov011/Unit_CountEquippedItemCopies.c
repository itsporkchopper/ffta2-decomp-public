#include "types.h"

typedef struct {
    u8 pad0[0x44];
    u16 h[5];
} S;

s32 Unit_CountEquippedItemCopies(S *s, u32 v) {
    s32 i;
    s32 n;
    i = n = 0;
    goto cond;
body:
    if (v == s->h[i]) n++;
    i++;
cond:
    if (i < 5) goto body;
    return n;
}

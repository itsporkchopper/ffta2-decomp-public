#include "types.h"
typedef struct { u8 pad[0x10]; u32 b[3]; u32 a[3]; u32 pad2; } E;
typedef struct { u8 pad[0x30]; u32 a[3]; u32 b[3]; } D;
#pragma opt_strength_reduction off
void func_020c629c(D *d, E *s, s32 n)
{
    u32 i, j;
    for (i = 0; (s32)i < n; i++) {
        for (j = 0; j < 3; j++) d->a[j] |= s[i].a[j];
        for (j = 0; j < 3; j++) d->b[j] |= s[i].b[j];
    }
}

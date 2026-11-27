#include "types.h"
typedef struct {
    u16 h0;
    u16 h2;
    u8 b4;
    u8 b5;
    u8 pad[0x10];
    s16 s[4];
} D;
s32 MenuWidget_HasEntryResultValues(D *d)
{
    s32 i;
    if (d == 0) return 0;
    if (d->h0 != 0) return 1;
    if (d->h2 != 0) return 1;
    if (d->b4 != 0) return 1;
    if (d->b5 != 0) return 1;
    i = 0;
    goto cond;
body:
    if (d->s[i] != 0) return 1;
    i++;
cond:
    if (i < 4) goto body;
    return 0;
}

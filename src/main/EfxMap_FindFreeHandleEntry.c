#include "types.h"

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
    u32 f;
    u32 g;
} E;

extern E gEfxMapHandleEntries[8];

#pragma opt_strength_reduction off
E *EfxMap_FindFreeHandleEntry(void)
{
    s32 i = 0;

    goto cond;
body:
    if (gEfxMapHandleEntries[i].a == 0) {
        return &gEfxMapHandleEntries[i];
    }
    i++;
cond:
    if (i < 8) goto body;
    return 0;
}

#include "types.h"

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
    u32 f;
    s8 st;
    u8 pad[3];
} E;

extern E gEfxMapHandleEntries[8];

#pragma opt_strength_reduction off
u32 EfxMap_FindSharedResourceGroup(u32 key, E *self)
{
    s32 i = 0;
    E *p;

    goto cond;
body:
    p = &gEfxMapHandleEntries[i];
    if (p->a == 0) {
        goto fail;
    }
    if (p != self && p->b == key) {
        switch (p->st) {
        case 5:
        case 6:
            return p->c;
        }
    }
    i++;
cond:
    if (i < 8) goto body;
fail:
    return 0;
}

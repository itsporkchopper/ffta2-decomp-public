#include "types.h"

typedef struct {
    u32 id;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
} Slot;

extern Slot data_02127f28[8];
extern s32 EfxMap_TryReleaseEntry(Slot *);

#pragma opt_strength_reduction off
s32 EfxMap_RequestRelease(u32 id)
{
    s32 i;
    Slot *s;
    Slot *d;

    if (id == 0) return 0;
    i = 0;
    goto c;
b:
    s = &data_02127f28[i];
    if (s->id == 0) return 0;
    if (s->id == id) goto e;
    i++;
c:
    if (i < 8) goto b;
e:
    if (i == 8) return 0;
    if (EfxMap_TryReleaseEntry(s) == 1) {
        goto c2;
    b2:
        data_02127f28[i++] = data_02127f28[i];
    c2:
        if (i < 7) goto b2;
        data_02127f28[7].id = 0;
    }
    return 1;
}

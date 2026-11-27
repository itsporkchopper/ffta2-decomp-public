#include "types.h"

typedef struct {
    u32 handle;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
} Slot;

extern Slot gEfxMapHandleEntries[8];
extern s32 EfxMap_TryReleaseEntry(Slot *);

#pragma opt_strength_reduction off
s32 EfxMap_RequestRelease(u32 handle)
{
    s32 i;
    Slot *entry;
    Slot *d;

    if (handle == 0) return 0;
    i = 0;
    goto c;
b:
    entry = &gEfxMapHandleEntries[i];
    if (entry->handle == 0) return 0;
    if (entry->handle == handle) goto e;
    i++;
c:
    if (i < 8) goto b;
e:
    if (i == 8) return 0;
    if (EfxMap_TryReleaseEntry(entry) == 1) {
        goto c2;
    b2:
        gEfxMapHandleEntries[i++] = gEfxMapHandleEntries[i];
    c2:
        if (i < 7) goto b2;
        gEfxMapHandleEntries[7].handle = 0;
    }
    return 1;
}

#include "types.h"

typedef struct {
    u8 pad0[0x1ec];
    u8 f1ec;
    u8 playbackState;
    u8 pad1ee[4];
    u16 lo : 8;
    u16 b8 : 1;
} EfxMapStatusInstancePrefixView;

typedef struct {
    u32 handle;
    u32 resourceId;
    u32 resourceGroupAddress;
    EfxMapStatusInstancePrefixView *instance;
    u8 pad10[8];
    s8 entryState;
    u8 pad19[3];
} EfxMapStatusEntryView;

extern EfxMapStatusEntryView gEfxMapHandleEntries[8];

#pragma opt_strength_reduction off
s32 EfxMap_GetHandleStatus(u32 handle)
{
    s32 entryIndex;
    EfxMapStatusEntryView *entry;

    entryIndex = 0;
    goto c;
b:
    entry = &gEfxMapHandleEntries[entryIndex];
    if (entry->handle == 0) return 0;
    if (entry->handle == handle) {
        switch (entry->entryState) {
        case 0:
            return 0;
        case 1:
        case 2:
        case 3:
        case 4:
            return 1;
        case 5:
            return 2;
        case 7:
            return 5;
        default:
            break;
        }
        if (entry->instance == 0) return 0;
        if (entry->instance->b8 == 0) return 1;
        switch (entry->instance->playbackState) {
        case 0:
            return 4;
        case 1:
            return 3;
        case 2:
            return 3;
        case 3:
            return 5;
        case 4:
            return 4;
        case 5:
            return 4;
        case 6:
            return 4;
        case 7:
            return 3;
        default:
            return 1;
        }
    }
    entryIndex++;
c:
    if (entryIndex < 8) goto b;
    return 0;
}

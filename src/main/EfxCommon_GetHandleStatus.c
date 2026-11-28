#include "types.h"

typedef struct {
    s32 handle;
    s32 pad;
    s32 instanceAddress;
    s32 pad2;
} EfxCommonHandleEntryView;

typedef struct {
    u8 pad[0x1ed];
    u8 playbackState;
    u8 pad2[4];
    u16 lo : 8;
    u16 flag : 1;
} EfxCommonHandleStatusInstanceView;

extern struct {
    EfxCommonHandleEntryView handleEntries[32];
    s32 handleCounter;
} gEfxCommonFirstHandleKey;
extern EfxCommonHandleStatusInstanceView *gEfxCommonFirstInstanceAndFollowingEntriesStorage[][4];

u32 EfxCommon_GetHandleStatus(s32 handle)
{
    s32 entryIndex;
    EfxCommonHandleStatusInstanceView *instance;

    entryIndex = 0;
    goto cond;
body:
    if (handle == gEfxCommonFirstHandleKey.handleEntries[entryIndex].handle) {
        instance = gEfxCommonFirstInstanceAndFollowingEntriesStorage[entryIndex][0];
        if (instance == 0) {
            return 0;
        }
        if (instance->flag == 0) {
            return 1;
        }
        switch (instance->playbackState) {
        case 0:
            return 2;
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
        default:
            return 1;
        }
    }
    entryIndex++;
cond:
    if (entryIndex < 32) goto body;
    return 0;
}

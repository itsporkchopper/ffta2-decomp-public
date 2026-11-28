#include "types.h"
#pragma opt_strength_reduction off

typedef struct {
    s32 handle;
    s32 pad;
    s32 instanceAddress;
    s32 pad2;
} EfxCommonHandleEntryView;

typedef struct {
    u8 pad[0x1ed];
    u8 playbackState;
} EfxCommonPlaybackStatePrefixView;

extern struct {
    EfxCommonHandleEntryView handleEntries[32];
    s32 handleCounter;
} gEfxCommonFirstHandleKey;
extern EfxCommonPlaybackStatePrefixView *gEfxCommonFirstInstanceAndFollowingEntriesStorage[][4];

void EfxCommon_SetPlaybackState(s32 handle, u8 playbackState)
{
    s32 entryIndex;
    EfxCommonPlaybackStatePrefixView *instance;
    s32 currentPlaybackState;

    entryIndex = 0;
    goto cond;
body:
    if (handle == gEfxCommonFirstHandleKey.handleEntries[entryIndex].handle) {
        instance = gEfxCommonFirstInstanceAndFollowingEntriesStorage[entryIndex][0];
        currentPlaybackState = instance->playbackState;
        if (currentPlaybackState != 0 && currentPlaybackState != 1) {
            return;
        }
        instance->playbackState = playbackState;
        return;
    }
    entryIndex++;
cond:
    if (entryIndex < 32) goto body;
}

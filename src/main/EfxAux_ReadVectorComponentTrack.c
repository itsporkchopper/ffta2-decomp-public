#include "types.h"
#pragma opt_strength_reduction off

typedef struct {
    u32 *keyframeWords;
    u8 pad[4];
    u8 b8[4];
    u8 keyframeCount;
} EfxAuxTrackView;

extern void MI_CpuCopy8(void *, void *, u32);
extern u32 *Mem_AllocByCategory(u32, u32);

u8 *EfxAux_ReadVectorComponentTrack(EfxAuxTrackView *track, u8 *serializedCursor)
{
    s32 i;

    MI_CpuCopy8(serializedCursor, (u8 *)track + 8, 2);
    track->keyframeCount = serializedCursor[2];
    serializedCursor += 3;
    if (track->keyframeCount != 0) {
        track->keyframeWords = Mem_AllocByCategory(track->keyframeCount << 3, 0);
        i = 0;
        goto cond;
    body:
        MI_CpuCopy8(serializedCursor, &track->keyframeWords[i * 2], 4);
        MI_CpuCopy8(serializedCursor + 4, &track->keyframeWords[i * 2 + 1], 4);
        serializedCursor += 8;
        i++;
    cond:
        if (i < track->keyframeCount) goto body;
    }
    return serializedCursor;
}

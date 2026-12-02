#include "types.h"

typedef struct NnsArcStreamPlayerView {
    u8 pad0[0xe8];
    u8 sub[0x28];
    s32 f0 : 1;
    s32 f1 : 1;
    s32 f2 : 1;
    s32 f3 : 1;
    s32 w114;
    s32 w118;
    u32 w11c;
    s32 channelUseCount;
    u8 pad124[0x28];
    s32 *p14c;
    u32 w150;
    s32 w154;
    s32 w158;
    s32 w15c;
    u8 pad160[8];
    void (*fn168)(struct NnsArcStreamPlayerView *);
    u32 w16c;
    void (*fn170)(struct NnsArcStreamPlayerView *);
} NnsArcStreamPlayerView;


extern void NNS_SndStrmFreeChannel(NnsArcStreamPlayerView *o);

void NnsArcStream_ReleaseChannels(NnsArcStreamPlayerView *player)
{
    if (player->channelUseCount == 0) {
        return;
    }
    if (--player->channelUseCount == 0) {
        NNS_SndStrmFreeChannel(player);
    }
}

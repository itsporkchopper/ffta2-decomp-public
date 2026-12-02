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
    s32 w120;
    u8 pad124[0x28];
    s32 *p14c;
    u32 w150;
    s32 w154;
    s32 w158;
    s32 w15c;
    u8 pad160[8];
    void (*shutdownCallback)(struct NnsArcStreamPlayerView *);
    u32 w16c;
    void (*fn170)(struct NnsArcStreamPlayerView *);
} NnsArcStreamPlayerView;


extern struct { u32 w0; u8 *p; } gNnsArchiveStreamPrepareThreadLookupBase;
extern u8 gNnsArchiveStreamThreadCommandList[];
extern void NnsArcStream_ReleaseChannels(NnsArcStreamPlayerView *o);
extern void NnsArcStream_RemovePlayerCommands(void *a, NnsArcStreamPlayerView *o);
extern void NnsArcStream_ReleasePlayer(NnsArcStreamPlayerView *o);

void NnsArcStream_ShutdownPlayer(NnsArcStreamPlayerView *player)
{
    u8 *prepareThreadBase;
    if (!player->f0) {
        return;
    }
    NnsArcStream_ReleaseChannels(player);
    player->shutdownCallback(player);
    NnsArcStream_RemovePlayerCommands(gNnsArchiveStreamThreadCommandList, player);
    prepareThreadBase = gNnsArchiveStreamPrepareThreadLookupBase.p;
    if (prepareThreadBase != 0) {
        NnsArcStream_RemovePlayerCommands(prepareThreadBase + 0x4e0, player);
    }
    NnsArcStream_ReleasePlayer(player);
}

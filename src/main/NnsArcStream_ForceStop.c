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
    void (*fn168)(struct NnsArcStreamPlayerView *);
    u32 w16c;
    void (*stopCallback)(struct NnsArcStreamPlayerView *);
} NnsArcStreamPlayerView;


extern struct { u32 w0; u8 *p; } gNnsArchiveStreamPrepareThreadLookupBase;
extern u8 gNnsArchiveStreamThreadMutex[];
extern void OS_LockMutex(void *a);
extern void OS_UnlockMutex(void *a);
extern void NNS_SndStrmStop(NnsArcStreamPlayerView *o);
extern void NnsArcStream_ShutdownPlayer(NnsArcStreamPlayerView *o);

void NnsArcStream_ForceStop(NnsArcStreamPlayerView *player)
{
    u8 *prepareThreadBase;
    OS_LockMutex(gNnsArchiveStreamThreadMutex);
    prepareThreadBase = gNnsArchiveStreamPrepareThreadLookupBase.p;
    if (prepareThreadBase != 0) {
        OS_LockMutex(prepareThreadBase + 0x4c8);
    }
    if (player->f1) {
        NNS_SndStrmStop(player);
    }
    if (player->f0) {
        player->stopCallback(player);
    }
    NnsArcStream_ShutdownPlayer(player);
    OS_UnlockMutex(gNnsArchiveStreamThreadMutex);
    prepareThreadBase = gNnsArchiveStreamPrepareThreadLookupBase.p;
    if (prepareThreadBase != 0) {
        OS_UnlockMutex(prepareThreadBase + 0x4c8);
    }
}

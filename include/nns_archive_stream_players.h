#ifndef NNS_ARCHIVE_STREAM_PLAYERS_H
#define NNS_ARCHIVE_STREAM_PLAYERS_H

#include "types.h"

typedef struct NnsArchiveStreamPlayerAccessView {
    u8 pad0[0xe8];
    u8 sub[0x28];
    s32 activeFlag : 1;
    s32 playFlag : 1;
    s32 startFlag : 1;
    s32 fadeOutFlag : 1;
    s32 finishCounter;
    s32 prepareFlag;
    u32 w11c;
    s32 w120;
    u8 pad124[0x28];
    s32 *p14c;
    u32 w150;
    s32 initialVolume;
    s32 externalVolume;
    s32 cachedVolume;
    u8 pad160[8];
    void (*fn168)(struct NnsArchiveStreamPlayerAccessView *);
    u32 w16c;
    void (*fn170)(struct NnsArchiveStreamPlayerAccessView *);
} NnsArchiveStreamPlayerAccessView;

extern NnsArchiveStreamPlayerAccessView gNnsArchiveStreamPlayers[];

#endif

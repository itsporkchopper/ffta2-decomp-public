#ifndef FFTA2_NNS_SOUND_STREAM_CHANNELS_H
#define FFTA2_NNS_SOUND_STREAM_CHANNELS_H

#include "types.h"

typedef struct {
    void *buffer;
    s32 volumeOffset;
} NnsSoundStreamChannel;

typedef char NnsSoundStreamChannelSize[(sizeof(NnsSoundStreamChannel) == 8) ? 1 : -1];

extern NnsSoundStreamChannel gNnsStreamChannels[16];

#endif

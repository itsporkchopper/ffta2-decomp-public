#include "types.h"
extern void SNDi_SetPlayerParam(u32, u32, u32, u32);
void SND_SetPlayerChannelPriority(u32 playerId, u32 channelPriority) {
    SNDi_SetPlayerParam(playerId, 4, channelPriority, 1);
}

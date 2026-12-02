#include "types.h"
extern void SNDi_SetPlayerParam(u32, u32, u32, u32);
void SND_SetPlayerVolume(u32 playerId, u32 volume) {
    SNDi_SetPlayerParam(playerId, 6, volume, 2);
}

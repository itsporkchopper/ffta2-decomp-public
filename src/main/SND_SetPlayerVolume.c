#include "types.h"
extern void SNDi_SetPlayerParam(u32, u32, u32, u32);
void SND_SetPlayerVolume(u32 a, u32 b) {
    SNDi_SetPlayerParam(a, 6, b, 2);
}

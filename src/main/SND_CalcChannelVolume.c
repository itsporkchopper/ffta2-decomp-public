#include "types.h"
extern u8 gSndVolumeTable[];
u16 SND_CalcChannelVolume(s32 v) {
    u32 t;
    s32 r;
    if (v < -0x2d3) {
        v = -0x2d3;
    } else if (v > 0) {
        v = 0;
    }
    t = gSndVolumeTable[v + 0x2d3];
    if (v < -0xf0) {
        r = 3;
    } else if (v < -0x78) {
        r = 2;
    } else if (v < -0x3c) {
        r = 1;
    } else {
        r = 0;
    }
    return t | (r << 8);
}

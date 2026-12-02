#include "types.h"
extern void SNDi_LockMutex(void);
extern void SNDi_UnlockMutex(void);
u8 *SND_GetWaveDataAddress(u8 *waveArc, u32 waveIndex) {
    u32 address;
    SNDi_LockMutex();
    address = ((u32 *)(waveArc + 0x3c))[waveIndex];
    if (address != 0) {
        if (address < 0x2000000) address = (u32)(waveArc + address);
    } else {
        address = 0;
    }
    SNDi_UnlockMutex();
    return (u8 *)address;
}

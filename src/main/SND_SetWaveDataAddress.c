#include "types.h"
extern void SNDi_LockMutex(void);
extern void SNDi_UnlockMutex(void);
extern void DC_StoreRange(void *, u32);
void SND_SetWaveDataAddress(u8 *waveArc, u32 waveIndex, u32 address) {
    SNDi_LockMutex();
    ((u32 *)(waveArc + 0x3c))[waveIndex] = address;
    DC_StoreRange(&((u32 *)(waveArc + 0x3c))[waveIndex], 4);
    SNDi_UnlockMutex();
}

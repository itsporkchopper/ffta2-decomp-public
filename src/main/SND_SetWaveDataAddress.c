#include "types.h"
extern void SNDi_LockMutex(void);
extern void SNDi_UnlockMutex(void);
extern void DC_StoreRange(void *, u32);
void SND_SetWaveDataAddress(u8 *o, u32 i, u32 v) {
    SNDi_LockMutex();
    ((u32 *)(o + 0x3c))[i] = v;
    DC_StoreRange(&((u32 *)(o + 0x3c))[i], 4);
    SNDi_UnlockMutex();
}

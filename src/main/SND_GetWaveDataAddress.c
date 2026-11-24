#include "types.h"
extern void SNDi_LockMutex(void);
extern void SNDi_UnlockMutex(void);
u8 *SND_GetWaveDataAddress(u8 *o, u32 i) {
    u32 v;
    SNDi_LockMutex();
    v = ((u32 *)(o + 0x3c))[i];
    if (v != 0) {
        if (v < 0x2000000) v = (u32)(o + v);
    } else {
        v = 0;
    }
    SNDi_UnlockMutex();
    return (u8 *)v;
}

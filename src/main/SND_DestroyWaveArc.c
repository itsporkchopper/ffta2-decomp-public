#include "types.h"
typedef struct SndWaveArcSlot SndWaveArcSlot;
struct SndWaveArcSlot { SndWaveArcSlot *waveArc; SndWaveArcSlot *nextSlot; };
typedef struct { u8 pad[0x18]; SndWaveArcSlot *slotListHead; } SndWaveArcView;
extern void SNDi_LockMutex(void);
extern void SNDi_UnlockMutex(void);
extern void DC_StoreRange(void *, u32);
void SND_DestroyWaveArc(SndWaveArcView *waveArc) {
    SndWaveArcSlot *slot;
    SNDi_LockMutex();
    slot = waveArc->slotListHead;
    if (slot != 0) {
        do {
            SndWaveArcSlot *nextSlot = slot->nextSlot;
            slot->waveArc = 0;
            slot->nextSlot = 0;
            DC_StoreRange(slot, 8);
            slot = nextSlot;
        } while (slot != 0);
    }
    SNDi_UnlockMutex();
}

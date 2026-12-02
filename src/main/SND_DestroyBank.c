#include "types.h"
typedef struct SndWaveArcSlot SndWaveArcSlot;
typedef struct SndWaveArcView SndWaveArcView;
struct SndWaveArcView { u8 pad[0x18]; SndWaveArcSlot *slotListHead; };
struct SndWaveArcSlot { SndWaveArcView *waveArc; SndWaveArcSlot *nextSlot; };
typedef struct { u8 pad[0x18]; SndWaveArcSlot waveArcSlots[4]; } SndBankView;
extern void SNDi_LockMutex(void);
extern void SNDi_UnlockMutex(void);
extern void DC_StoreRange(void *, u32);
void SND_DestroyBank(SndBankView *bank) {
    SndWaveArcSlot *slot;
    s32 i;
    SNDi_LockMutex();
    slot = bank->waveArcSlots;
    i = 0;
    do {
        SndWaveArcView *waveArc = bank->waveArcSlots[i].waveArc;
        if (waveArc != 0) {
            SndWaveArcSlot *listEntry = waveArc->slotListHead;
            if (slot == listEntry) {
                waveArc->slotListHead = bank->waveArcSlots[i].nextSlot;
                DC_StoreRange(waveArc, 0x3c);
            } else {
                if (listEntry != 0) {
                    do {
                        SndWaveArcSlot *nextEntry = listEntry->nextSlot;
                        if (slot == nextEntry) break;
                        listEntry = nextEntry;
                    } while (listEntry != 0);
                }
                listEntry->nextSlot = bank->waveArcSlots[i].nextSlot;
                DC_StoreRange(listEntry, 8);
            }
        }
        i++;
        slot++;
    } while (i < 4);
    SNDi_UnlockMutex();
}

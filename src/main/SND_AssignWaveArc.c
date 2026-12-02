#include "types.h"
typedef struct SndWaveArcSlot SndWaveArcSlot;
typedef struct SndWaveArcView SndWaveArcView;
struct SndWaveArcView { u8 pad[0x18]; SndWaveArcSlot *slotListHead; };
struct SndWaveArcSlot { SndWaveArcView *waveArc; SndWaveArcSlot *nextSlot; };
typedef struct { u8 pad[0x18]; SndWaveArcSlot waveArcSlots[4]; } SndBankView;
extern void SNDi_LockMutex(void);
extern void SNDi_UnlockMutex(void);
extern void DC_StoreRange(void *, u32);
void SND_AssignWaveArc(SndBankView *bank, u32 slotIndex, SndWaveArcView *waveArc) {
    SNDi_LockMutex();
    if (bank->waveArcSlots[slotIndex].waveArc != 0) {
        SndWaveArcSlot *listEntry;
        if (waveArc == bank->waveArcSlots[slotIndex].waveArc) {
            SNDi_UnlockMutex();
            return;
        }
        listEntry = bank->waveArcSlots[slotIndex].waveArc->slotListHead;
        if (&bank->waveArcSlots[slotIndex] == listEntry) {
            bank->waveArcSlots[slotIndex].waveArc->slotListHead = bank->waveArcSlots[slotIndex].nextSlot;
            DC_StoreRange(bank->waveArcSlots[slotIndex].waveArc, 0x3c);
        } else {
            if (listEntry != 0) {
                do {
                    SndWaveArcSlot *nextEntry = listEntry->nextSlot;
                    if (&bank->waveArcSlots[slotIndex] == nextEntry) break;
                    listEntry = nextEntry;
                } while (listEntry != 0);
            }
            listEntry->nextSlot = bank->waveArcSlots[slotIndex].nextSlot;
            DC_StoreRange(listEntry, 8);
        }
    }
    {
        SndWaveArcSlot *previousHead = waveArc->slotListHead;
        waveArc->slotListHead = &bank->waveArcSlots[slotIndex];
        bank->waveArcSlots[slotIndex].nextSlot = previousHead;
        bank->waveArcSlots[slotIndex].waveArc = waveArc;
    }
    SNDi_UnlockMutex();
    DC_StoreRange(bank, 0x3c);
    DC_StoreRange(waveArc, 0x3c);
}

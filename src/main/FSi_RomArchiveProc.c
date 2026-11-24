#include "types.h"

extern u32 gFsRomState;
extern void CARD_LockRom(u32);
extern void CARD_UnlockRom(u32);

u32 FSi_RomArchiveProc(u32 a, u32 msg)
{
    switch (msg) {
    case 9:
        CARD_LockRom((u16)gFsRomState);
        return 0;
    case 10:
        CARD_UnlockRom((u16)gFsRomState);
        return 0;
    case 1:
        return 4;
    default:
        return 8;
    }
}

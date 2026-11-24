#include "types.h"

extern u32 gFsRomState[];
extern void FSi_OnRomReadDone(u32);
extern void CARDi_ReadRom(u32, u32, u32, u32, u32, u32, u32);

u32 FSi_ReadRomCallback(u32 archive, u32 destination, u32 position, u32 length)
{
    CARDi_ReadRom(gFsRomState[1], position, destination, length, (u32)FSi_OnRomReadDone, archive, 1);
    return 6;
}

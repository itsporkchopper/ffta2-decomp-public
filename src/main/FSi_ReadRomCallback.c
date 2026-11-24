#include "types.h"

extern u32 data_0212095c[];
extern void FSi_OnRomReadDone(u32);
extern void func_020102e4(u32, u32, u32, u32, u32, u32, u32);

u32 FSi_ReadRomCallback(u32 archive, u32 destination, u32 position, u32 length)
{
    func_020102e4(data_0212095c[1], position, destination, length, (u32)FSi_OnRomReadDone, archive, 1);
    return 6;
}

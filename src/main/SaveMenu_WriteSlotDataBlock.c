#include "types.h"

extern void SaveMenu_WriteBackupBlocking(u32 a, u32 b, u32 c, u32 d, u32 e);

void SaveMenu_WriteSlotDataBlock(u32 a, u32 b, u32 c, u32 d)
{
    SaveMenu_WriteBackupBlocking(a, d, c, 0x1608, b * 0x1608 + 0xd1d8);
}

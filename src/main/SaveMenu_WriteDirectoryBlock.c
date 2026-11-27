#include "types.h"

extern u32 SaveMenu_CalculateBlockChecksum(void *p, u32 n);
extern void SaveMenu_WriteBackupBlocking(u32 a, u32 b, void *c, u32 d, u32 e);

void SaveMenu_WriteDirectoryBlock(u32 a, u32 *p, u32 n, u32 b)
{
    *p = 0;
    *p = SaveMenu_CalculateBlockChecksum(p, 0xdc);
    SaveMenu_WriteBackupBlocking(a, b, p, 0xdc, n * 0xdc);
}

#include "types.h"

extern void SaveMenu_WriteBackupBlocking(u32 a, u32 b, u32 c, u32 d, u32 e);

void SaveMenu_WriteEncodedMainPayload(u32 a, u32 idx, u32 c, u32 d)
{
    SaveMenu_WriteBackupBlocking(a, d, c, 0x3408, idx * 0x3408 + 0x1b8);
}

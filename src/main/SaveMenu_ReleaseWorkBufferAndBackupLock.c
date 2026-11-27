#include "types.h"

typedef struct { u8 pad[8]; u32 f8; } G;
extern G data_021325e4;
extern void Mem_Free(u32 a);
extern void OS_ReleaseLockID(u32 a);

void SaveMenu_ReleaseWorkBufferAndBackupLock(u16 *p)
{
    if (data_021325e4.f8 != 0) {
        Mem_Free(data_021325e4.f8);
        data_021325e4.f8 = 0;
    }
    OS_ReleaseLockID(*p);
    *p = 0;
}

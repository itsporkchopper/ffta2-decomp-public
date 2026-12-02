#include "types.h"

typedef struct { u8 pad[8]; u32 workBuffer; } G;
extern G gSystemAgbCartridgeCompatibilityFlag;
extern u32 Mem_AllocFromHeap(u32 heapId, u32 size, u32 unusedParameter, u32 fromFront);
extern s32 SaveMenu_ProbeBackupCapacity(u32 backupLockIdOut);

static inline BOOL ge(s32 v) { return v >= 0; }

BOOL SaveMenu_AllocateWorkBufferAndProbeBackup(u32 a)
{
    gSystemAgbCartridgeCompatibilityFlag.workBuffer = Mem_AllocFromHeap(5, 0x4bc8, 3, 1);
    return ge(SaveMenu_ProbeBackupCapacity(a));
}

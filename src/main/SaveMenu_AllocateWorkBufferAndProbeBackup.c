#include "types.h"

typedef struct { u8 pad[8]; u32 f8; } G;
extern G gSystemAgbCartridgeCompatibilityFlag;
extern u32 Mem_AllocFromHeap(u32 a, u32 b, u32 c, u32 d);
extern s32 SaveMenu_ProbeBackupCapacity(u32 a);

static inline BOOL ge(s32 v) { return v >= 0; }

BOOL SaveMenu_AllocateWorkBufferAndProbeBackup(u32 a)
{
    gSystemAgbCartridgeCompatibilityFlag.f8 = Mem_AllocFromHeap(5, 0x4bc8, 3, 1);
    return ge(SaveMenu_ProbeBackupCapacity(a));
}

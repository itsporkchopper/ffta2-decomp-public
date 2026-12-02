#include "types.h"
typedef struct { u8 pad[0x18]; u32 backupTotalSize; } O;
typedef struct { O *f0; } G;
extern G gCardCommonAndThreadStack;
u32 CARD_GetBackupTotalSize(void) {
    return gCardCommonAndThreadStack.f0->backupTotalSize;
}

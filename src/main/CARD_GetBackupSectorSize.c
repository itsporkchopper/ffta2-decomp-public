#include "types.h"
typedef struct { u8 pad[0x1c]; u32 backupSectorSize; } O;
typedef struct { O *f0; } G;
extern G gCardCommonAndThreadStack;
u32 CARD_GetBackupSectorSize(void) {
    return gCardCommonAndThreadStack.f0->backupSectorSize;
}

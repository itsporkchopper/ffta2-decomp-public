#include "types.h"
typedef struct { u8 pad[4]; u32 currentBackupType; } O;
typedef struct { O *f0; } G;
extern G gCardCommonAndThreadStack;
u32 CARD_GetCurrentBackupType(void) {
    return gCardCommonAndThreadStack.f0->currentBackupType;
}

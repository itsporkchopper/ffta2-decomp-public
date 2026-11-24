#include "types.h"
typedef struct { u8 pad[0x114]; u32 f114; } G;
extern G gCardCommonAndThreadStack;
BOOL CARDi_TryWaitAsync(void) {
    return (gCardCommonAndThreadStack.f114 & 4) == 0;
}

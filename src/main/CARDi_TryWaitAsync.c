#include "types.h"
typedef struct { u8 pad[0x114]; u32 f114; } G;
extern G data_02120b20;
BOOL CARDi_TryWaitAsync(void) {
    return (data_02120b20.f114 & 4) == 0;
}

#include "types.h"
typedef struct { u8 pad[4]; u32 f; } O;
typedef struct { O *f0; } G;
extern G data_02120b20;
u32 CARD_GetCurrentBackupType(void) {
    return data_02120b20.f0->f;
}

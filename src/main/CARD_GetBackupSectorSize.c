#include "types.h"
typedef struct { u8 pad[0x1c]; u32 f; } O;
typedef struct { O *f0; } G;
extern G data_02120b20;
u32 CARD_GetBackupSectorSize(void) {
    return data_02120b20.f0->f;
}

#include "types.h"

typedef struct O {
    u8 pad0[8];
    u32 f8;
    u32 fc;
    u32 f10;
} O;

extern u32 FSi_SendCommand(O *, u32);

BOOL FS_CloseFile(O *o)
{
    if (FSi_SendCommand(o, 8) == 0) {
        return 0;
    }
    o->f8 = 0;
    o->f10 = 0xe;
    o->fc &= ~0x30;
    return 1;
}

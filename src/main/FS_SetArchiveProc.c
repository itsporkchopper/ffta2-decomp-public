#include "types.h"

typedef struct O {
    u8 pad0[0x54];
    u32 f54, f58;
} O;

void FS_SetArchiveProc(O *o, u32 a, u32 b)
{
    if (b == 0) {
        a = 0;
    } else if (a == 0) {
        b = 0;
    }
    o->f54 = a;
    o->f58 = b;
}

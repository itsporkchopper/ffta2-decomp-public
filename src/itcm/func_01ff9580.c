#include "types.h"
typedef struct {
    u8 pad[0x806];
    u8 f806;
} R;
R *func_01ff9580(R *r)
{
    return (R *)((u8 *)r + (r->f806 << 4));
}

#include "types.h"
typedef struct {
    u8 pad[0x805];
    u8 f805;
} R;
R *func_01ff9574(R *r)
{
    return (R *)((u8 *)r + (r->f805 << 4));
}

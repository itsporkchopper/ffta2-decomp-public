#include "types.h"
typedef struct { u8 pad[8]; u16 n; } H;
H *func_0203c160(H *h)
{
    return (H *)((u8 *)h + h->n * 16);
}

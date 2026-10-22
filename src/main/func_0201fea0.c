#include "types.h"

typedef struct {
    u32 pad[2];
    u32 f8;
} H;

u32 func_0201fea0(H *h)
{
    return h->f8;
}

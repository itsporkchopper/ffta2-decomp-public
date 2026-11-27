#include "types.h"

void EfxPool_ApplyDirectionFlags(u32 *p, u32 v)
{
    switch (v) {
    case 0:
        break;
    case 1:
        *p |= 4;
        break;
    case 2:
        *p |= 2;
        break;
    case 3:
        *p |= 6;
        break;
    }
}

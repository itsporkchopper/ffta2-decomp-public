#include "types.h"
void Map_ProjectWorldPosition(s16 *a, s16 *b, s16 *c, s16 d, s16 e, s16 f)
{
    if (a != 0) {
        *a = (d - f) >> 1;
        *a += 0x200;
    }
    if (b != 0) {
        *b = ((d + f) >> 2) - (e >> 1);
        *b += 0x100;
    }
    if (c != 0) {
        *c = d + f;
        *c += 0x80;
    }
}

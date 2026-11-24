#include "types.h"
void Map_ProjectWorldPositionVector(s16 *o, s16 *i)
{
    o[0] = (i[0] - i[2]) >> 1;
    o[0] += 0x200;
    o[1] = ((i[0] + i[2]) >> 2) - (i[1] >> 1);
    o[1] += 0x100;
    o[2] = i[0] + i[2];
    o[2] += 0x80;
}

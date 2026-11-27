#include "types.h"
void Map_WorldToTilePositionVector(u8 *o, s16 *i)
{
    o[0] = i[0] / 32;
    o[1] = i[1] / 16;
    o[2] = i[2] / 32;
}

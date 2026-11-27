#include "types.h"
void Map_TileToWorldPositionVector(s16 *o, u8 *i)
{
    o[0] = i[0] * 32 + 16;
    o[1] = i[1] * 16;
    o[2] = i[2] * 32 + 16;
}

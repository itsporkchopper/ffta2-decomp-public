#include "types.h"
void Map_TileToWorldPosition(s16 *a, s16 *b, s16 *c, s32 d, s16 e, s16 f)
{
    if (a != 0) *a = d * 32 + 16;
    if (b != 0) *b = e * 16;
    if (c != 0) *c = f * 32 + 16;
}

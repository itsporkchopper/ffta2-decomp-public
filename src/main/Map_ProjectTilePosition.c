#include "types.h"
extern void Map_ProjectWorldPosition(s16 *, s16 *, s16 *, s16, s16, s16);
void Map_ProjectTilePosition(s16 *a, s16 *b, s16 *c, s16 d, s16 e, s16 f)
{
    Map_ProjectWorldPosition(a, b, c, d * 32 + 16, e * 16, f * 32 + 16);
}

#include "types.h"
extern void Map_TileToWorldPositionVector(s16 *, void *);
extern void Map_ProjectWorldPositionVector(s16 *, s16 *);
void Map_ProjectTilePositionVector(s16 *o, void *p)
{
    s16 b[3];
    Map_TileToWorldPositionVector(b, p);
    Map_ProjectWorldPositionVector(o, b);
}

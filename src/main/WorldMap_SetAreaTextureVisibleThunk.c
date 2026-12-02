#include "types.h"
extern void WorldMap_SetAreaTextureVisible(int visible);
void WorldMap_SetAreaTextureVisibleThunk(int visible)
{
    WorldMap_SetAreaTextureVisible(visible);
}

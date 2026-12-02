#include "world_map_state.h"
extern WorldMapState *gWorldMap;
void WorldMap_SetAreaTextureVisible(int visible)
{
    gWorldMap->areaTextureHidden = (visible == 0);
}

#include "world_map_state.h"
extern WorldMapState *gWorldMap;
BOOL WorldMap_IsMusicChangeComplete(void)
{
    switch (gWorldMap->musicChangeTask) { default: return 0; case 0: return 1; }
}

#include "world_map_state.h"
extern WorldMapState *gWorldMap;
extern void WorldMap_ChangeMusicTask();
extern u32 Task_Create();
void WorldMap_StartMusicChange(u8 musicSelector)
{
    gWorldMap->musicSelector = musicSelector;
    gWorldMap->musicChangeTask = Task_Create(6, WorldMap_ChangeMusicTask, 0x400, 0xa3);
}

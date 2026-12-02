#include "world_map_state.h"
extern WorldMapState *gWorldMap;
extern void WorldMap_FadeOutAndUnloadMusic();
extern void WorldMap_LoadAndStartMusic();
extern void Task_Kill();
void WorldMap_ChangeMusicTask(u32 task)
{
    WorldMap_FadeOutAndUnloadMusic(task, 0x1e);
    WorldMap_LoadAndStartMusic(task, gWorldMap->musicSelector ? 0x26 : 0x24);
    Task_Kill(task);
    gWorldMap->musicChangeTask = 0;
}

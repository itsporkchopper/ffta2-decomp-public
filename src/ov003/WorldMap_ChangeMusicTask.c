#include "types.h"
extern u8 *gWorldMap;
extern void WorldMap_FadeOutAndUnloadMusic();
extern void WorldMap_LoadAndStartMusic();
extern void Task_Kill();
void WorldMap_ChangeMusicTask(u32 task)
{
    WorldMap_FadeOutAndUnloadMusic(task, 0x1e);
    WorldMap_LoadAndStartMusic(task, gWorldMap[0x8375] ? 0x26 : 0x24);
    Task_Kill(task);
    *(u32 *)(gWorldMap + 0x1b8) = 0;
}

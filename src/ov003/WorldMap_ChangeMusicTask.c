#include "types.h"
extern u8 *gWorldMap;
extern void WorldMap_FadeOutAndUnloadMusic();
extern void WorldMap_LoadAndStartMusic();
extern void Task_Kill();
void WorldMap_ChangeMusicTask(u32 a)
{
    WorldMap_FadeOutAndUnloadMusic(a, 0x1e);
    WorldMap_LoadAndStartMusic(a, gWorldMap[0x8375] ? 0x26 : 0x24);
    Task_Kill(a);
    *(u32 *)(gWorldMap + 0x1b8) = 0;
}

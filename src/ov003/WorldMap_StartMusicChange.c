#include "types.h"
extern u8 *gWorldMap;
extern void WorldMap_ChangeMusicTask();
extern u32 Task_Create();
void WorldMap_StartMusicChange(u8 musicSelector)
{
    gWorldMap[0x8375] = musicSelector;
    *(u32 *)(gWorldMap + 0x1b8) = Task_Create(6, WorldMap_ChangeMusicTask, 0x400, 0xa3);
}

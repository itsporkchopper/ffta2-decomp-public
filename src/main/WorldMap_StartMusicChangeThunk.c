#include "types.h"
extern void WorldMap_StartMusicChange(u8 musicSelector);
void WorldMap_StartMusicChangeThunk(u8 musicSelector)
{
    WorldMap_StartMusicChange(musicSelector);
}

#include "types.h"
extern void WorldMap_StartMusicChange(void);
void WorldMap_StartMusicChangeThunk(void)
{
    WorldMap_StartMusicChange();
}
